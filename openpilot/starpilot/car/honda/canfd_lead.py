"""Honda CAN FD: use the car's own object list for the lead radard hands to the planner.

There is no radar lead on this car, and at 100 m and more the camera model often reports a slower car as fast as we
are, or not at all. The planner then keeps the gas on and has to brake later. The car's object list
(canfd_objects.py) has the right speed by then, but it also reports cars that are no obstacle. So an object counts
only once it has stayed in our path for HOLD with a settled speed, and then it
  - becomes the lead when the model has none but hints at a slower car, or there is no more room to wait for a hint, or
  - lowers the speed of the model's lead when both are at the same distance.
The hint is needed because the list sometimes shows a slower car on an empty road. For a real one the camera's chance of a
car rises, or the speed it reads drops, well before it reports a lead.
Far away the list's speed sometimes swings by 20 km/h and more within a second or two. No car gains speed that fast on
the highway, so after such a jump the lowest readings are not believed: for SWING_TIME the highest recent one counts,
unless the camera sees the car that slow too or it is closer than SWING_DISTANCE.
Apart from the following case below it never makes a lead faster, and never farther away. Easing off and braking stay
entirely with the planner.

Behind a car at about our own speed the camera reads its speed a few km/h too slow and jumping, so we ease off and
catch up again and again. There the list's steadier speed replaces it, for both of the model's leads. It may then be
faster than the camera by FOLLOW_RAISE at most, and not at all while closing in, at a short gap, when the camera sees
it brake, after a swing, or when the two disagree by more than twice that.

When the car ahead brakes hard the camera sees it, but reads only about half of it. The planner then expects that car to
keep more speed than it will and brakes late. The list's speed gives the real deceleration, so within BRAKE_DISTANCE the
lead gets that instead, for as long as the camera sees the car brake and to the extent that we need to brake for it.
"""
import math
from collections import deque
from collections.abc import Iterable

import numpy as np

from opendbc.car.honda.canfd_objects import OBJECT_TRACK_ID_BASE
from opendbc.car.honda.values import HondaFlags
from openpilot.common.realtime import DT_MDL

MIN_SPEED = 60.0 / 3.6
MIN_DISTANCE = 20.0  # m; the camera is reliable closer than this
MIN_OBJECT_SPEED = 4.0  # m/s; signs, bridges and parked cars are left to the camera
MIN_CLOSING = 0.5
HALF_WIDTH = 1.3  # m either side of the model's path
HOLD = 0.7  # s
SETTLED = 2.0  # m/s; a car just picked up far ahead reads too slow at first and then speeds up
MAX_STEP = 6.0  # m; the id was given to another vehicle
SWING = 3.0  # m/s gained within SWING_RISE; more than a car can do at MIN_SPEED and above
SWING_RISE = 1.0  # s
SWING_TIME = 3.0  # s
SWING_DISTANCE = 60.0  # m; no such jumps were recorded closer than this
CAMERA_AGREES = 2.0  # m/s
MIN_CORRECTION = 0.5
HINT_TIME = 1.0  # s
HINT_PROB = 0.05  # with nothing in our path the camera stays below this 94 % of the time
HINT_SLOWER = 5.0 / 3.6  # m/s
HINT_BRAKING = 0.6  # m/s2; an object that needs this much counts without a hint
HINT_ROOM = 20.0  # m left behind it
FOLLOW_HOLD = 1.5  # s as the nearest object in our path
FOLLOW_DISTANCE = 90.0  # m
FOLLOW_RAISE = 2.5  # m/s
FOLLOW_RAMP = 1.0  # m/s of raise gained per second
FOLLOW_CLOSING = (2.0, 3.0)  # m/s; full raise below the first, none above the second
FOLLOW_GAP = (1.6, 2.0)  # s; none below the first, full above the second
FOLLOW_LEAD_BRAKE = (-0.5, -1.0)  # m/s2 seen by the camera, which notices braking 0.3 s before the list; none below the second
FOLLOW_NEARER = 0.15  # the camera's car may be this much nearer than the object, else it may be a car cutting in
BRAKE_HOLD = 1.5  # s as the nearest object in our path
BRAKE_WINDOW = 0.6  # s of the list's speed the deceleration is taken from
BRAKE_DISTANCE = 60.0  # m; the list's speed does not swing closer than this
BRAKE_LIST = 1.5  # m/s2 in the list
BRAKE_CAMERA = 0.4  # m/s2 seen by the camera
BRAKE_RATIO = 3.0  # at most this many times what the camera sees, so it ends when the car ahead stops braking
BRAKE_MAX = 5.0  # m/s2
BRAKE_DISAGREE = 3.5  # m/s the list may be faster than the camera; it follows braking later
BRAKE_AHEAD = 1.5  # s the car ahead is expected to keep braking
BRAKE_ROOM = 10.0  # m left behind it
BRAKE_NEEDED = (0.8, 1.6)  # m/s2 we then need ourselves; no change below the first, all of it above the second
BRAKE_MIN_SPEED = 8.0  # m/s
MATCH = 0.3  # of the larger distance; the camera reads far cars up to a third too far away


def supported(cp) -> bool:
  return bool(cp.brand == 'honda' and cp.flags & HondaFlags.BOSCH_CANFD and
              cp.openpilotLongitudinalControl and not cp.passive)


def path_objects(sm) -> list[tuple[int, float, float, float]]:
  """The car's object list as (id, distance, offset from the model's path, relative speed)."""
  if not (sm.alive['radarTracks'] and sm.valid['radarTracks'] and sm.alive['modelV2'] and sm.valid['modelV2']):
    return []
  points = [p for p in sm['radarTracks'].points if p.trackId >= OBJECT_TRACK_ID_BASE]
  position = sm['modelV2'].position
  x, y = list(position.x), list(position.y)
  if not points or len(x) < 2 or len(x) != len(y):
    return []
  # object lateral is left positive, the model's path right positive
  return [(int(p.trackId), float(p.dRel), float(p.yRel + np.interp(p.dRel, x, y)), float(p.vRel)) for p in points]


class SpeedTrack:
  """Speed of one object, without the dips of a swinging reading."""
  def __init__(self, dt: float):
    self.rise: deque[float] = deque(maxlen=max(round(SWING_RISE / dt), 1) + 1)
    self.frames = max(round(SWING_TIME / dt), 1)
    self.recent: deque[float] = deque(maxlen=self.frames)
    self.hold = 0
    self.distance = math.nan

  def update(self, distance: float, speed: float) -> float:
    self.distance = distance
    self.rise.append(speed)
    self.recent.append(speed)
    self.hold = self.frames if speed - min(self.rise) >= SWING else max(self.hold - 1, 0)
    return max(self.recent) if self.hold else speed


class CameraHint:
  """Whether the camera saw any sign of a slower car within HINT_TIME, also when it is too unsure to report a lead."""
  def __init__(self, dt: float):
    self.frames = max(round(HINT_TIME / dt), 1)
    self.recent: deque[tuple[float, float]] = deque(maxlen=self.frames)

  def observe(self, sm) -> None:
    model = sm['modelV2']
    if sm.alive['modelV2'] and sm.valid['modelV2'] and len(model.leadsV3) and len(model.velocity.x):
      self.update(float(model.leadsV3[0].prob), float(model.leadsV3[0].v[0] - model.velocity.x[0]))
    else:
      self.recent.clear()

  def update(self, prob: float, v_rel: float) -> None:
    if math.isfinite(prob) and math.isfinite(v_rel):
      self.recent.append((prob, v_rel))
    else:
      self.recent.clear()

  @property
  def present(self) -> bool:
    if len(self.recent) < self.frames:
      return True  # not known yet: the object counts, as it would without this check
    return max(p for p, _ in self.recent) >= HINT_PROB or float(np.median([v for _, v in self.recent])) <= -HINT_SLOWER


def braking_needed(distance: float, closing: float, room: float = HINT_ROOM) -> float:
  return closing ** 2 / (2.0 * max(distance - room, 1.0)) if closing > 0.0 else 0.0


class NearestObject:
  """The nearest object in our path and how hard it brakes. Unlike the rest of this file it also works below MIN_SPEED."""
  def __init__(self, dt: float):
    self.dt = dt
    self.speeds: deque[float] = deque(maxlen=max(round(BRAKE_WINDOW / dt), 2) + 1)
    self.reset()

  def reset(self) -> None:
    self.identifier: int | None = None
    self.distance = 0.0
    self.time = 0.0
    self.speeds.clear()

  def update(self, v_ego: float, objects: Iterable[tuple[int, float, float, float]]) -> None:
    in_path = [o for o in objects if all(math.isfinite(x) for x in o[1:]) and abs(o[2]) <= HALF_WIDTH and o[1] > 0.0]
    if v_ego < BRAKE_MIN_SPEED or not in_path:
      self.reset()
      return
    identifier, distance, _, v_rel = min(in_path, key=lambda o: o[1])
    if identifier != self.identifier or abs(distance - self.distance) > MAX_STEP:
      self.reset()
    self.identifier, self.distance = identifier, distance
    self.time += self.dt
    self.speeds.append(v_ego + v_rel)

  @property
  def deceleration(self) -> float:
    """Slope of the speed over BRAKE_WINDOW, positive when braking; 0 until it is known."""
    if self.time < BRAKE_HOLD or len(self.speeds) < (self.speeds.maxlen or 0):
      return 0.0
    return -float(np.polyfit(np.arange(len(self.speeds)) * self.dt, list(self.speeds), 1)[0])

  def is_car_of(self, lead: dict) -> bool:
    return self.identifier is not None and (1.0 - FOLLOW_NEARER) * self.distance <= lead['dRel'] <= self.distance / (1.0 - MATCH)


class CanfdLeadPolicy:
  def __init__(self, dt: float = DT_MDL):
    self.dt = dt
    self.frames = max(round(HOLD / dt), 1)
    self.history: dict[int, deque[tuple[float, float]]] = {}
    self.speeds: dict[int, SpeedTrack] = {}
    self.hint = CameraHint(dt)
    self.nearest = NearestObject(dt)
    self.followed: tuple[int, float, float] | None = None  # id, distance, speed
    self.follow_time = 0.0
    self.raise_limit = 0.0

  def reset(self) -> None:
    self.history = {}
    self.speeds = {}
    self.nearest.reset()
    self.follow_reset()

  def follow_reset(self) -> None:
    self.followed = None
    self.follow_time = self.raise_limit = 0.0

  def steady_speeds(self, v_ego: float, objects: list[tuple[int, float, float, float]]) -> dict[int, float]:
    """Followed for every object, also beside our path or faster than we are: a swing may start there."""
    previous, self.speeds = self.speeds, {}
    steady = {}
    for identifier, distance, _, v_rel in objects:
      if not (math.isfinite(distance) and math.isfinite(v_rel)):
        continue
      track = previous.get(identifier)
      if track is None or abs(distance - track.distance) > MAX_STEP:
        track = SpeedTrack(self.dt)
      steady[identifier] = track.update(distance, v_ego + v_rel)
      self.speeds[identifier] = track
    return steady

  def select(self, v_ego: float, objects: Iterable[tuple[int, float, float, float]]) -> tuple[float, float, float] | None:
    """(distance, speed as reported, speed without dips) of the nearest slower car that has settled in our path."""
    objects = list(objects)
    steady = self.steady_speeds(v_ego, objects)
    previous, self.history = self.history, {}
    if v_ego < MIN_SPEED:
      return None
    best = None
    for identifier, distance, offset, v_rel in objects:
      speed = v_ego + v_rel
      if not (math.isfinite(distance) and math.isfinite(offset) and math.isfinite(v_rel) and distance >= MIN_DISTANCE and
              abs(offset) <= HALF_WIDTH and speed >= MIN_OBJECT_SPEED and -v_rel >= MIN_CLOSING):
        continue
      seen = previous.get(identifier)
      if seen is None or abs(distance - seen[-1][0]) > MAX_STEP:
        seen = deque(maxlen=self.frames)
      seen.append((distance, speed))
      self.history[identifier] = seen
      settled = len(seen) == self.frames and speed - min(s for _, s in seen) <= SETTLED
      if settled and (best is None or distance < best[0]):
        best = distance, speed, steady[identifier] if distance >= SWING_DISTANCE else speed
    return best

  def lead(self, camera: dict | None, v_ego: float, objects: Iterable[tuple[int, float, float, float]],
           hint: bool = True) -> dict | None:
    """The lead to use instead of the camera's (None: it has none); None to leave it as it is."""
    found = self.select(v_ego, objects)
    if found is None:
      return None
    distance, reported, speed = found
    if camera is not None and camera['vLead'] <= speed + CAMERA_AGREES:
      speed = reported
    if v_ego - speed < MIN_CLOSING:
      return None
    if camera is None:
      if not hint and braking_needed(distance, v_ego - speed) < HINT_BRAKING:
        return None
      return {'present': True, 'dRel': distance, 'yRel': 0.0, 'vRel': speed - v_ego, 'vLead': speed, 'vLeadK': speed,
              'aLeadK': 0.0, 'aLeadTau': 0.3, 'modelProb': 0.0, 'radar': False, 'radarTrackId': -1}
    if (abs(camera['dRel'] - distance) >= max(MATCH * max(camera['dRel'], distance), 5.0) or
        speed > camera['vLead'] - MIN_CORRECTION):
      return None
    return camera | {'dRel': min(camera['dRel'], distance), 'vRel': speed - v_ego, 'vLead': speed, 'vLeadK': speed,
                     'aLeadK': min(camera['aLeadK'], 0.0)}

  def observe_follow(self, v_ego: float, objects: Iterable[tuple[int, float, float, float]]) -> None:
    """Keep track of the nearest object in our path, slower or faster. Call once per frame, after lead()."""
    in_path = [o for o in objects if all(math.isfinite(x) for x in o[1:]) and abs(o[2]) <= HALF_WIDTH and o[1] > 0.0]
    if v_ego < MIN_SPEED or not in_path:
      self.follow_reset()
      return
    identifier, distance, _, v_rel = min(in_path, key=lambda o: o[1])
    if self.followed is None or self.followed[0] != identifier or abs(distance - self.followed[1]) > MAX_STEP:
      self.follow_reset()
    self.followed = identifier, distance, v_ego + v_rel
    self.follow_time += self.dt
    track = self.speeds.get(identifier)
    if (self.follow_time < FOLLOW_HOLD or not MIN_DISTANCE <= distance <= FOLLOW_DISTANCE or track is None or track.hold):
      self.raise_limit = 0.0
      return
    allowed = FOLLOW_RAISE * min(float(np.interp(-v_rel, FOLLOW_CLOSING, (1.0, 0.0))),
                                 float(np.interp(distance / v_ego, FOLLOW_GAP, (0.0, 1.0))))
    self.raise_limit = min(self.raise_limit + FOLLOW_RAMP * self.dt, allowed)

  def follow(self, camera: dict, v_ego: float) -> dict | None:
    """The model's lead with the steadier speed of the car we follow; None to leave it as it is."""
    if self.followed is None or self.raise_limit <= 0.0:
      return None
    _, distance, speed = self.followed
    if not (1.0 - FOLLOW_NEARER) * distance <= camera['dRel'] <= distance / (1.0 - MATCH):
      return None
    difference = speed - camera['vLead']
    if difference > 0.0:
      limit = (self.raise_limit * float(np.interp(difference, (FOLLOW_RAISE, 2.0 * FOLLOW_RAISE), (1.0, 0.0))) *
               float(np.interp(-camera['aLeadK'], [-a for a in FOLLOW_LEAD_BRAKE], (1.0, 0.0))))
      speed = camera['vLead'] + min(difference, limit)
    return camera | {'vRel': speed - v_ego, 'vLead': speed, 'vLeadK': speed}

  def lead_acceleration(self, camera: dict, v_ego: float) -> float | None:
    """How the car ahead really brakes, as far as that matters for us; None when the camera's reading will do."""
    seen, listed = -camera['aLeadK'], self.nearest.deceleration
    if (not math.isfinite(seen + camera['vLead']) or seen < BRAKE_CAMERA or listed < BRAKE_LIST or self.nearest.distance > BRAKE_DISTANCE or
        not self.nearest.is_car_of(camera)):
      return None
    speed = self.nearest.speeds[-1]
    if speed - camera['vLead'] > BRAKE_DISAGREE:
      return None
    braking = min(listed, BRAKE_RATIO * seen, BRAKE_MAX)
    closing = v_ego - (min(speed, camera['vLead']) - braking * BRAKE_AHEAD)
    needed = braking_needed(min(self.nearest.distance, camera['dRel']), closing, BRAKE_ROOM)
    share = float(np.interp(needed, BRAKE_NEEDED, (0.0, 1.0)))
    return -(seen + share * (braking - seen)) if share > 0.0 and braking > seen else None

  def braking(self, lead: dict | None, accel: float) -> dict | None:
    if lead is None or not self.nearest.is_car_of(lead):
      return lead
    return lead | {'aLeadK': min(lead['aLeadK'], accel)}

  def update(self, sm, radar_state, v_ego: float) -> None:
    self.hint.observe(sm)
    cs = sm['carState']
    if cs.leftBlinker or cs.rightBlinker:
      self.reset()
      return
    objects = path_objects(sm)
    one, two = (lead.to_dict() if lead.present else None for lead in (radar_state.leadOne, radar_state.leadTwo))
    better = self.lead(one, v_ego, objects, self.hint.present)
    self.observe_follow(v_ego, objects)
    if better is None and one is not None:
      better = self.follow(one, v_ego)
    second = self.follow(two, v_ego) if two is not None else None
    self.nearest.update(v_ego, objects)
    if one is not None and (accel := self.lead_acceleration(one, v_ego)) is not None:
      better, second = self.braking(better or one, accel), self.braking(second or two, accel)
    if better is not None:
      radar_state.leadOne = better
    if second is not None:
      radar_state.leadTwo = second
