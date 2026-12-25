from types import SimpleNamespace

import numpy as np
import pytest

from opendbc.car.honda.canfd_objects import OBJECT_TRACK_ID_BASE
from opendbc.car.honda.interface import CarInterface
from opendbc.car.honda.values import CAR, HondaFlags
from openpilot.cereal import messaging
from openpilot.selfdrive.controls.lib.longitudinal_planner import LongitudinalPlanner
from openpilot.selfdrive.controls.radard import RadarD
from openpilot.starpilot.longitudinal.early_slowing import (
  EASE_ACCEL, FIRM_ACCEL, JERK, MAX_ALONE, MIN_NEED, MIN_SPEED, REARM, EarlySlowing, object_need, path_objects, required_decel, supported,
)
from openpilot.starpilot.longitudinal.tests.test_cruise_ceiling import V_EGO, messages
from openpilot.starpilot.models.road_context import model_road_context

DT = 0.05
V = 30.0
CAMERA = {'prob': 0.2, 'v_lead': V - 10.0}
OBJECT = {'objects': [(130.0, -0.5, -18.0)]}


def run(policy, seconds, target=0.1, **kw):
  args = {'active': True, 'lead_present': False, 'prob': 0.0, 'v_lead': V, 'v_ego': V} | kw
  return [policy.update(target, **args) for _ in range(round(seconds / DT))]


def ready():
  policy = EarlySlowing(DT)
  run(policy, 2.0)
  return policy


def cp(long=True, canfd=True):
  p = CarInterface.get_non_essential_params(CAR.HONDA_ACCORD)
  p.openpilotLongitudinalControl = long
  p.flags = int(HondaFlags.BOSCH_CANFD) if canfd else 0
  return p


def test_only_canfd_honda_with_openpilot_longitudinal():
  assert supported(cp())
  assert not supported(cp(long=False))
  assert not supported(cp(canfd=False))


@pytest.mark.parametrize('sign', [CAMERA, OBJECT])
def test_one_sign_alone_only_eases_off(sign):
  assert object_need(OBJECT['objects'], V) > -EASE_ACCEL
  out = run(ready(), 3.0, **sign)
  assert out[-1] == pytest.approx(EASE_ACCEL) and min(out) >= EASE_ACCEL
  assert np.abs(np.diff([0.1, *out])).max() <= JERK * DT + 1e-9


def test_both_signs_brake_as_needed_up_to_the_limit():
  out = run(ready(), 4.0, **CAMERA, **OBJECT)
  need = object_need(OBJECT['objects'], V)
  assert out[-1] == pytest.approx(max(-need, FIRM_ACCEL)) and out[-1] < EASE_ACCEL
  assert run(ready(), 4.0, **CAMERA, objects=[(70.0, 0.0, -22.0)])[-1] == pytest.approx(FIRM_ACCEL)
  assert np.abs(np.diff([0.1, *out])).max() <= JERK * DT + 1e-9


@pytest.mark.parametrize('obj', [
  (130.0, 3.0, -18.0),  # next lane
  (130.0, 0.0, -2.0),  # hardly slower
  (130.0, 0.0, -29.0),  # standing still
  (200.0, 0.0, -8.0),  # far enough away
  (float('nan'), 0.0, -18.0), (130.0, float('nan'), -18.0), (130.0, 0.0, float('nan')),
])
def test_other_objects_do_nothing(obj):
  assert object_need([obj], V) == 0.0
  assert run(ready(), 2.0, objects=[obj]) == [0.1] * 40


def test_need_is_what_it_takes_to_leave_a_gap():
  assert required_decel(130.0, 12.0, 30.0) == pytest.approx(18.0**2 / 2 / (130.0 - 24.0))
  assert required_decel(130.0, 31.0, 30.0) == 0.0
  assert object_need(OBJECT['objects'], V) >= MIN_NEED


@pytest.mark.parametrize('sign', [CAMERA, OBJECT])
def test_blip_is_ignored(sign):
  policy = ready()
  assert run(policy, 0.1, **sign) == [0.1, 0.1]
  assert run(policy, 1.0) == [0.1] * 20


def test_never_raises_the_request():
  rng = np.random.default_rng(1)
  policy = EarlySlowing(DT)
  for _ in range(20000):
    target = float(rng.uniform(-3.5, 2.0))
    objects = [(float(rng.uniform(20, 180)), float(rng.normal(0, 1.5)), float(rng.uniform(-30, 5))) for _ in range(rng.integers(0, 3))]
    out = policy.update(target, active=rng.random() > 0.01, lead_present=rng.random() < 0.1, prob=float(rng.random() * 0.6),
                        v_lead=float(rng.uniform(5.0, 35.0)), v_ego=float(rng.uniform(15.0, 35.0)), objects=objects)
    assert min(target, FIRM_ACCEL) <= out <= target


def test_harder_braking_passes_straight_through():
  policy = ready()
  run(policy, 1.0, **CAMERA, **OBJECT)
  assert run(policy, 0.5, target=-3.0, lead_present=True, **CAMERA, **OBJECT) == [-3.0] * 10


@pytest.mark.parametrize('sign', [CAMERA, OBJECT])
def test_a_lone_sign_gives_up_and_waits(sign):
  out = run(ready(), MAX_ALONE + REARM, **sign)
  released = round((MAX_ALONE + 2.0) / DT)
  assert sum(min(a, 0.0) for a in out) * DT >= EASE_ACCEL * (MAX_ALONE + 1.0)
  assert out[released:] == [0.1] * (len(out) - released)


def test_release_is_smooth():
  policy = ready()
  held = run(policy, 1.5, **OBJECT)
  out = run(policy, 4.0)
  assert out[-1] == 0.1
  assert np.abs(np.diff([held[-1], *out])).max() <= JERK * DT + 1e-9


def test_a_confirmed_or_just_departed_car_does_not_start_it():
  policy = ready()
  assert run(policy, 2.0, lead_present=True, **CAMERA, **OBJECT) == [0.1] * 40
  assert run(policy, 0.8, **CAMERA, **OBJECT) == [0.1] * 16


def test_only_at_highway_speed():
  slow = MIN_SPEED - 0.5
  assert run(ready(), 2.0, prob=0.2, v_lead=5.0, v_ego=slow, objects=[(60.0, 0.0, -12.0)]) == [0.1] * 40


def test_driver_input_ends_it_at_once():
  policy = ready()
  assert run(policy, 1.0, **CAMERA, **OBJECT)[-1] < 0.0
  assert run(policy, 0.05, active=False, **CAMERA, **OBJECT) == [0.1]


@pytest.mark.parametrize('bad', [float('nan'), float('inf')])
def test_bad_model_values_do_nothing(bad):
  assert run(ready(), 1.0, prob=bad, v_lead=V - 6.0) == [0.1] * 20
  assert run(ready(), 1.0, prob=0.2, v_lead=bad) == [0.1] * 20


class SM(dict):
  def __init__(self, data):
    super().__init__(data)
    self.valid = self.alive = self.freq_ok = dict.fromkeys(data, True)
    self.logMonoTime = dict.fromkeys(data, 1)
    self.recv_time = dict.fromkeys(data, 0.0)


def tracks(distance=130.0, lateral=-0.5, speed=-18.0, base=OBJECT_TRACK_ID_BASE):
  msg = messaging.new_message('radarTracks')
  point = msg.radarTracks.init('points', 1)[0]
  point.trackId, point.dRel, point.yRel, point.vRel = base + 3, distance, lateral, speed
  return msg.radarTracks


def path_sm(points, y=0.0):
  model = messaging.new_message('modelV2').modelV2
  model.position.x, model.position.y = [0.0, 100.0, 200.0], [0.0, y / 2, y]
  return SM({'modelV2': model, 'radarTracks': points})


def test_offset_is_measured_from_the_models_path():
  assert path_objects(path_sm(tracks())) == [pytest.approx((130.0, -0.5, -18.0))]
  # a right curve: the path is right positive, the object's lateral left positive
  assert path_objects(path_sm(tracks(lateral=-3.0), y=4.0))[0][1] == pytest.approx(-0.4)


def test_missing_or_other_tracks_give_no_objects():
  assert path_objects(path_sm(tracks(base=0))) == []
  assert path_objects(SM({'modelV2': messaging.new_message('modelV2').modelV2, 'radarTracks': tracks()})) == []
  assert path_objects(SM({'modelV2': path_sm(tracks())['modelV2']})) == []
  for health in ('alive', 'valid'):
    sm = path_sm(tracks())
    setattr(sm, health, {'modelV2': True, 'radarTracks': False})
    assert path_objects(sm) == []


def test_normal_leads_and_models_never_see_the_objects():
  data, _ = messages()
  sm = SM({'modelV2': messaging.new_message('modelV2').modelV2, 'carState': data['carState'], 'radarTracks': tracks(),
           'slcState': messaging.new_message('slcState').slcState})
  sm.seen = sm.updated = dict.fromkeys(sm, True)
  sm.recv_frame = dict.fromkeys(sm, 1)
  sm.all_checks = lambda *_: True
  radard = RadarD()
  radard.update(sm, sm['radarTracks'])
  assert radard.tracks == {}
  sm.logMonoTime = dict.fromkeys(sm, 1)
  services = {'slcState': SimpleNamespace(frequency=20.), 'radarTracks': SimpleNamespace(frequency=20.)}
  with_objects = model_road_context(sm, 2, services)
  sm['radarTracks'] = messaging.new_message('radarTracks').radarTracks
  assert np.array_equal(with_objects, model_road_context(sm, 2, services))


def planner_targets(params, seconds=5.0, *, prob=0.0, v_lead=V_EGO - 6.0, objects=False, **change):
  planner = LongitudinalPlanner(params, init_v=V_EGO)
  data, _ = messages()
  data = SM(data | {'radarTracks': messaging.new_message('radarTracks').radarTracks})
  data['carControl'].longActive = True
  for key, value in change.items():
    setattr(data['carState'], key, value)
  model = data['modelV2']
  model.position.x, model.position.y = [float(x) for x in range(33)], [0.0] * 33
  lead = model.init('leadsV3', 1)[0]
  lead.x, lead.v = [120.0], [v_lead]
  out = []
  for frame in range(round(seconds / DT)):
    if frame * DT >= 1.5:
      lead.prob = prob
      if objects:
        data['radarTracks'] = tracks(distance=70.0, speed=10.0 - V_EGO)
    planner.update(data)
    out.append(planner.output_a_target)
  return np.array(out)


def test_planner_eases_off_only_on_this_car_and_only_without_driver_input():
  for sign in ({'prob': 0.3}, {'objects': True}):
    base, eased = planner_targets(cp(canfd=False), **sign), planner_targets(cp(), **sign)
    assert np.all(eased <= base + 1e-6) and np.array_equal(eased[:30], base[:30])
    assert eased.min() == pytest.approx(EASE_ACCEL, abs=1e-3) and base[30:].min() > EASE_ACCEL / 2
    for quiet in ({'gasPressed': True}, {'leftBlinker': True}, {'rightBlinker': True}):
      assert np.allclose(planner_targets(cp(), **sign, **quiet), planner_targets(cp(canfd=False), **sign, **quiet)), quiet
  assert np.allclose(planner_targets(cp()), planner_targets(cp(canfd=False)))
