"""Honda Accord 11G (Bosch CAN FD): the car's own list of tracked vehicles, on bus 1.

16 slots at 0x062..0x080 (even addresses), 64 bytes, 15 Hz. The list keeps coming while openpilot longitudinal has
silenced the radar's ACC messages. Layout found by eyezenheim2/openpilot (honda_objectd.py); the speed scale here
is fitted to how fast the reported distance changes (r = 0.99 over 700 samples):
  byte 4       object id, stable for the life of a track
  bytes 6-7    low 12 bits: distance, 0.053 m; top 4 bits: status, 1 = normal track
  bytes 8-9    lateral, 0.01 m around 0x6000, left positive
  bytes 10-11  relative speed, 0.11 m/s around 0x600
A new track starts with a wrong speed for about half a second, so a track is reported only once its distance
has followed a straight line for MIN_AGE, and with the smaller of the two closing speeds.

The tracks are published in radarTracks with ids from OBJECT_TRACK_ID_BASE up. They include cars that are no
obstacle, so radard's normal matching and the driving models leave that id range out; only
openpilot's canfd_lead.py uses it.
"""
import math
from collections import deque
from dataclasses import dataclass
from statistics import median

OBJECT_TRACK_ID_BASE = 1 << 32
OBJECT_ADDRS = frozenset(range(0x062, 0x082, 2))
LAST_ADDR = 0x080  # closes a sweep
DIST_SCALE, LAT_SCALE, SPEED_SCALE = 0.053, 0.01, 0.11
LAT_CENTER, SPEED_CENTER = 0x6000, 0x600
NORMAL = 1

MIN_AGE = 0.5  # s
WINDOW = 1.0  # s of distance used for the speed
MAX_RESIDUAL = 1.0  # m around the straight line
MAX_STEP = 6.0  # m between sweeps: the slot was given to another vehicle
MAX_GAP = 0.3  # s without a sweep: the list is stale


def decode(dat: bytes) -> tuple[int, float, float, float] | None:
  """(id, distance m, lateral m, relative speed m/s) of a normal track, None for an empty or other slot."""
  if len(dat) < 12:
    return None
  raw = dat[6] | dat[7] << 8
  if raw >> 12 != NORMAL or not raw & 0xFFF:
    return None
  return (dat[4], (raw & 0xFFF) * DIST_SCALE, ((dat[8] | dat[9] << 8) - LAT_CENTER) * LAT_SCALE,
          ((dat[10] | dat[11] << 8) - SPEED_CENTER) * SPEED_SCALE)


@dataclass(frozen=True)
class TrackedObject:
  track_id: int
  distance: float
  lateral: float
  relative_speed: float


def fit(xs: list[float], ys: list[float]) -> tuple[float, float]:
  """Slope of the least squares line and the RMS distance from it."""
  n = len(xs)
  mx, my = sum(xs) / n, sum(ys) / n
  sxx = sum((x - mx) ** 2 for x in xs)
  slope = sum((x - mx) * (y - my) for x, y in zip(xs, ys, strict=True)) / sxx if sxx > 0.0 else 0.0
  return slope, math.sqrt(sum((y - my - slope * (x - mx)) ** 2 for x, y in zip(xs, ys, strict=True)) / n)


class ObjectTracker:
  def __init__(self):
    self.history: dict[int, deque] = {}
    self.objects: list[TrackedObject] = []
    self.last = 0.0

  def sweep(self, t: float, slots) -> None:
    """One complete list at time t (s): an iterable of decode() results."""
    if not 0.0 < t - self.last <= MAX_GAP:
      self.history.clear()
    self.last = t
    slots = {slot[0]: slot for slot in slots if slot is not None}
    self.history = {i: h for i, h in self.history.items() if i in slots}
    self.objects = []
    for i, (_, distance, lateral, speed) in slots.items():
      h = self.history.setdefault(i, deque())
      if h and abs(distance - h[-1][1]) > MAX_STEP:
        h.clear()
      h.append((t, distance, speed))
      while t - h[0][0] > WINDOW:
        h.popleft()
      if t - h[0][0] < MIN_AGE:
        continue
      slope, residual = fit([x[0] - t for x in h], [x[1] for x in h])
      if residual <= MAX_RESIDUAL:
        self.objects.append(TrackedObject(i, distance, lateral, max(slope, median([x[2] for x in h][-8:]))))

  def current(self, t: float) -> list[TrackedObject]:
    return self.objects if 0.0 <= t - self.last <= MAX_GAP else []


class ObjectReader:
  """Collects the slots from raw CAN packets into sweeps."""
  def __init__(self, bus: int):
    self.bus = bus
    self.slots: dict[int, tuple | None] = {}
    self.tracker = ObjectTracker()

  def update(self, can_packets) -> None:
    for t, frames in can_packets:
      for frame in frames:
        address = frame[0]
        if address in OBJECT_ADDRS and frame[2] == self.bus:
          self.slots[address] = decode(frame[1])
          if address == LAST_ADDR:
            self.tracker.sweep(t * 1e-9, self.slots.values())
            self.slots = {}
