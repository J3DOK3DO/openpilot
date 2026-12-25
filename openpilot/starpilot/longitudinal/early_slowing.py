"""Honda CAN FD: slow down gently for slower traffic the camera model is not sure of yet.

Without radar the planner ignores a car until the model is over 50% sure of it, which at highway speed can come
only as the driver has to brake. Two earlier signs are used here: the car's own object list (canfd_objects.py),
which picks up slow traffic from about 150 m but also reports cars that are no obstacle, and the model's own
weak suspicion. Either one alone only eases off (EASE_ACCEL, MAX_ALONE seconds); FIRM_ACCEL needs both.
This can only lower the planner's request, never raise it. A confirmed car stays with the planner.
`warning` asks for the driver's attention (audio/early_warning.py) once a sign has lasted, or both agree.
"""
import math
from collections.abc import Iterable

import numpy as np

from opendbc.car.honda.canfd_objects import OBJECT_TRACK_ID_BASE
from opendbc.car.honda.values import HondaFlags

MIN_SPEED = 70.0 / 3.6
EASE_ACCEL = -1.0
FIRM_ACCEL = -2.0
JERK = 0.8

# The car's object list: (distance m, offset from our path m, speed relative to us m/s)
PATH_BASE, PATH_PER_M = 1.2, 0.005  # half width of our path; it is less certain far ahead
MIN_CLOSING = 3.0
MIN_OBJECT_SPEED = 4.0  # signs, bridges and parked cars are left to the camera
GAP_SECONDS, GAP_METERS = 1.5, 6.0  # the gap to have left once we match its speed
MIN_NEED = 0.5  # m/s^2 of steady braking that takes

# The model's first lead
WEAK_PROB = 0.05
CAMERA_MIN_CLOSING, CAMERA_FULL_CLOSING = 1.5, 4.0

CAMERA_ONSET = 0.15
OBJECT_ONSET = 0.15
RELEASE = 0.5
MAX_ALONE = 4.0
REARM = 5.0
WARN_AFTER = 0.5  # most false signs are shorter
LEAD_GONE = 1.0  # a car that just left our lane fades through the same weak range


def supported(cp) -> bool:
  return bool(cp.brand == 'honda' and cp.flags & HondaFlags.BOSCH_CANFD and
              cp.openpilotLongitudinalControl and not cp.passive)


def required_decel(distance: float, speed: float, v_ego: float) -> float:
  """Steady braking that matches the other car's speed with a following gap left."""
  closing = max(v_ego - speed, 0.0)
  return closing * closing / (2.0 * max(distance - (GAP_SECONDS * speed + GAP_METERS), 5.0))


def object_need(objects: Iterable[tuple[float, float, float]], v_ego: float) -> float:
  need = 0.0
  for distance, offset, v_rel in objects:
    speed = v_ego + v_rel
    if (math.isfinite(distance) and math.isfinite(offset) and math.isfinite(v_rel) and distance > 0.0 and
        abs(offset) <= PATH_BASE + PATH_PER_M * distance and -v_rel >= MIN_CLOSING and speed >= MIN_OBJECT_SPEED):
      need = max(need, required_decel(distance, speed, v_ego))
  return need if need >= MIN_NEED else 0.0


class EarlySlowing:
  def __init__(self, dt: float = 0.05):
    self.dt = dt
    self.reset()

  def reset(self) -> None:
    self.slowing = self.warning = False
    self.limit: float | None = None  # acceleration ceiling while easing in or out
    self.goal = 0.0
    self.camera_seen = self.object_seen = self.missing = self.alone = self.rearm = self.lead_gone = 0.0

  def _camera(self, prob: float, v_lead: float, v_ego: float) -> float:
    """0..1: how much slower the model's first, not yet confirmed lead looks."""
    if not (math.isfinite(prob) and math.isfinite(v_lead)) or prob < WEAK_PROB or v_ego - v_lead < CAMERA_MIN_CLOSING:
      return 0.0
    return min((v_ego - v_lead) / CAMERA_FULL_CLOSING, 1.0)

  def update(self, target: float, *, active: bool, lead_present: bool, prob: float, v_lead: float, v_ego: float,
             objects: Iterable[tuple[float, float, float]] = ()) -> float:
    if not active:
      self.reset()
      return target
    dt = self.dt
    camera, need = self._camera(prob, v_lead, v_ego), object_need(objects, v_ego)
    goal = min(EASE_ACCEL * camera, max(-need, FIRM_ACCEL if camera else EASE_ACCEL))
    self.camera_seen = self.camera_seen + dt if camera else 0.0
    self.object_seen = self.object_seen + dt if need else 0.0
    self.rearm = max(0.0, self.rearm - dt)
    self.lead_gone = 0.0 if lead_present else self.lead_gone + dt

    if not self.slowing:
      seen = self.camera_seen >= CAMERA_ONSET - dt / 2 or self.object_seen >= OBJECT_ONSET - dt / 2
      if (seen and v_ego >= MIN_SPEED and not lead_present and self.lead_gone >= LEAD_GONE and self.rearm == 0.0):
        self.slowing, self.missing, self.alone = True, 0.0, 0.0
        self.limit = max(target, 0.0) if self.limit is None else self.limit
    if self.slowing:
      self.missing = 0.0 if goal < 0.0 else self.missing + dt
      self.alone = 0.0 if camera and need else self.alone + dt
      if self.missing >= RELEASE or self.alone >= MAX_ALONE:
        self.slowing, self.warning, self.rearm = False, False, REARM
      elif goal < 0.0:
        self.goal = goal
        self.warning |= bool(camera and need) or max(self.camera_seen, self.object_seen) >= WARN_AFTER - dt / 2

    if self.limit is None:
      return target
    if self.slowing:
      self.limit = max(self.goal, self.limit - JERK * dt) if self.limit > self.goal else min(self.goal, self.limit + JERK * dt)
    else:
      self.limit += JERK * dt
      if self.limit >= target:
        self.limit = None
        return target
    return min(target, self.limit)


def path_objects(sm) -> list[tuple[float, float, float]]:
  """The car's object list as (distance, offset from the model's path, relative speed); empty when either is missing."""
  try:
    if not (sm.alive['radarTracks'] and sm.valid['radarTracks']):
      return []
    points = [p for p in sm['radarTracks'].points if p.trackId >= OBJECT_TRACK_ID_BASE]
    position = sm['modelV2'].position
    x, y = list(position.x), list(position.y)
  except (AttributeError, KeyError):
    return []
  if not points or len(x) < 2 or len(x) != len(y):
    return []
  # object lateral is left positive, the model's path right positive
  return [(float(p.dRel), float(p.yRel + np.interp(p.dRel, x, y)), float(p.vRel)) for p in points]
