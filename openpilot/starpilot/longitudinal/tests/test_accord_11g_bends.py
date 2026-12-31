"""The Accord 11G slows for bends to a speed its power steering can hold."""

from types import SimpleNamespace as NS

import pytest

from opendbc.car.honda.interface import CarInterface as Honda
from opendbc.car.honda.values import CAR
from opendbc.car.toyota.interface import CarInterface as Toyota
from opendbc.car.toyota.values import CAR as TOYOTA
from openpilot.selfdrive.controls.lib.longitudinal_planner import A_CRUISE_MIN, LongitudinalPlanner
from openpilot.starpilot.curve_speed.learning import CURVATURES, LearnedCurve
from openpilot.starpilot.curve_speed.runtime import Frame, Runtime
from openpilot.starpilot.curve_speed.target import CurveProfile, MARGIN_RAMP as STEP, curvature_margin, evaluate
from openpilot.starpilot.longitudinal.accord_11g_bends import BRAKE, LATERAL_ACCEL, MARGIN_RAMP, BendLimits, bend_limits
from openpilot.starpilot.longitudinal.cruise_ceiling import CurveCeiling
from openpilot.starpilot.longitudinal.tests.test_cruise_ceiling import messages
from openpilot.starpilot.longitudinal.tests.test_cruise_ceiling import V_EGO

DT = 0.05
STEERING_LIMIT = 2.0  # m/s^2
MAPPED = {'version': 1, 'buckets': {str(k): {'average': 2.4 if k > 0.004 else 1.3, 'count': 600} for k in CURVATURES}}
# As learned in real driving: the driver takes tighter bends with a little more sideways accel, without a sudden jump
DRIVEN = {'version': 1, 'buckets': {str(k): {'average': 1.6 if k < 0.0036 else 1.8 if k < 0.0045 else 2.1, 'count': 600} for k in CURVATURES}}


class Inputs(dict):
  def __init__(self, values, stamp):
    super().__init__(values)
    self.logMonoTime = {'modelV2': stamp}


def car(candidate=CAR.HONDA_ACCORD_11G, interface=Honda, **changes):
  cp = interface.get_non_essential_params(candidate)
  cp.openpilotLongitudinalControl = True
  for name, value in changes.items():
    setattr(cp, name, value)
  return cp


def test_only_the_accord_11g_with_openpilot_longitudinal_gets_bend_limits():
  assert bend_limits(car()) == BendLimits(1.8, 1.2, (0.0025, 0.0035))
  others = (car(openpilotLongitudinalControl=False), car(dashcamOnly=True), car(passive=True), car(CAR.HONDA_ACCORD), car(CAR.HONDA_CIVIC_2022),
            car(CAR.HONDA_CRV_6G), car(TOYOTA.TOYOTA_COROLLA_TSS2, Toyota), NS())
  for cp in others:
    assert bend_limits(cp) is None
  assert LongitudinalPlanner(car()).curve_brake == BRAKE
  for cp in others[:-1]:
    assert LongitudinalPlanner(cp).curve_brake == abs(A_CRUISE_MIN)


def test_the_limit_caps_the_learned_level_and_keeps_a_lower_one():
  learned = LearnedCurve.load(MAPPED).curve
  for curvature, expected in ((0.008, LATERAL_ACCEL), (0.0025, learned.comfort(0.0025))):
    profile = CurveProfile((curvature,), (0.0,), 100)
    speed = evaluate(profile, learned, 45.0, comfort_limit=LATERAL_ACCEL).speed_mps
    assert speed ** 2 * curvature == pytest.approx(expected)
  assert learned.comfort(0.008) > STEERING_LIMIT and learned.comfort(0.0025) < LATERAL_ACCEL
  for limit in (0.0, -1.0, 4.1, float('nan')):
    with pytest.raises(ValueError):
      evaluate(CurveProfile((0.008,), (0.0,), 100), learned, 45.0, comfort_limit=limit)


def lowest_accel(cp, *, curve_mps=None, set_mps=100 / 3.6, **kwargs):
  planner = LongitudinalPlanner(cp, init_v=V_EGO)
  accel = []
  for n in range(1, 60):
    fields, _ = messages(**kwargs)
    fields['carControl'].longActive = True
    fields['carState'].vCruise = set_mps * 3.6
    planner.update(Inputs(fields, n * 50_000_000), curve_ceiling=CurveCeiling(curve_mps, n * 50_000_000) if curve_mps else None)
    accel.append(planner.a_cruise)
  return min(accel)


def test_firmer_braking_only_for_bends_and_only_on_this_car():
  assert lowest_accel(car(), curve_mps=V_EGO - 5) == pytest.approx(-BRAKE)
  assert lowest_accel(car(), curve_mps=V_EGO - 0.3) == pytest.approx(-0.3)
  assert lowest_accel(car(), set_mps=V_EGO - 5) == pytest.approx(A_CRUISE_MIN)
  assert lowest_accel(car(CAR.HONDA_CIVIC_2022), curve_mps=V_EGO - 5) == pytest.approx(A_CRUISE_MIN)


def drive_into_bend(cp, *, speed_mps=85 / 3.6, curvature=0.0055, seen_at_m=130.0, seen_ahead=1.0, margin_ramp=None,
                    learned=MAPPED):
  """Drive a straight road into a bend the model sees late; returns the highest sideways accel and the braking used.

  seen_ahead: how sharp the model sees it from 30 m on, against how sharp it is."""
  planner = LongitudinalPlanner(cp, init_v=speed_mps)
  runtime = Runtime(learned, enabled=True)
  if (limits := bend_limits(cp)) is not None:
    runtime.comfort_limit = limits.lateral_accel
    runtime.margin_ramp = margin_ramp or limits.margin_ramp
  to_bend, v, a, lateral, braking = 200.0, speed_mps, 0.0, [], []
  for n in range(1, 500):
    now = n * 50_000_000
    distances = tuple(i * 6.0 for i in range(33))
    curvatures = tuple(curvature * (seen_ahead if d >= 30 else 1.0) if to_bend <= seen_at_m and d >= to_bend else 0.0 for d in distances)
    here = curvature if to_bend <= 0 else 0.0
    result = runtime.step(Frame(now, now, True, CurveProfile(curvatures, distances, now), True, True, True, False, speed_mps, v,
                                here, False, False, False, False, 1, False))
    fields, _ = messages()
    fields['carControl'].longActive = True
    fields['carState'].vCruise = speed_mps * 3.6
    fields['carState'].vEgo = v
    planner.update(Inputs(fields, now), curve_ceiling=CurveCeiling(result.ceiling_mps, now) if result.ceiling_mps else None)
    runtime.confirm_applied(now, applied=planner.last_curve_ceiling_applied)
    a += (float(planner.output_a_target) - a) * DT / 0.5
    v += a * DT
    to_bend -= v * DT
    lateral.append(here * v * v)
    braking.append(a)
    if to_bend < -80:
      return max(lateral), min(braking)
  raise AssertionError("never got through the bend")


def test_the_car_enters_a_bend_seen_late_at_a_speed_the_steering_can_hold():
  lateral, braking = drive_into_bend(car())
  assert lateral < STEERING_LIMIT
  assert -BRAKE - 0.05 <= braking < -0.5
  # The same bend with what every other car gets: too fast for this car's steering.
  assert drive_into_bend(car(CAR.HONDA_CIVIC_2022))[0] > STEERING_LIMIT + 0.4


def test_a_bend_that_turns_out_tighter_than_seen_is_slowed_for_earlier():
  # seen as 0.0039 until 30 m before it, 0.0050 in fact
  bend = {'curvature': 0.005, 'seen_ahead': 0.78, 'learned': DRIVEN}
  lateral, braking = drive_into_bend(car(), **bend)
  late_lateral, _ = drive_into_bend(car(), margin_ramp=STEP, **bend)
  assert lateral < STEERING_LIMIT < late_lateral
  assert braking >= -BRAKE - 0.05


def wanted(curvature, ramp, distance=40.0):
  return evaluate(CurveProfile((curvature,), (distance,), 100), LearnedCurve.load(DRIVEN).curve, 45.0,
                  comfort_limit=LATERAL_ACCEL, margin_ramp=ramp).speed_mps * 3.6


def test_the_wanted_speed_falls_gradually_while_a_bend_tightens():
  curvatures = [k * 1e-5 for k in range(200, 600)]
  speeds = [wanted(k, MARGIN_RAMP) for k in curvatures]
  drops = [a - b for a, b in zip(speeds, speeds[1:], strict=False)]
  assert max(drops) < 0.5  # km/h for each 0.00001 1/m
  step = [wanted(k, STEP) for k in curvatures]
  assert max(a - b for a, b in zip(step, step[1:], strict=False)) > 5.0
  assert all(a <= b + 1e-9 for a, b in zip(speeds, step, strict=True))  # never faster than before
  for k in (0.002, 0.0025, 0.004, 0.0055):  # wider and tighter bends are as before
    assert wanted(k, MARGIN_RAMP) == wanted(k, STEP)
  for k in (0.003, 0.0045):  # close by the model is right, so no margin
    assert wanted(k, MARGIN_RAMP, 29.0) == wanted(k, STEP, 29.0)


def test_other_cars_keep_the_margin_they_had():
  assert Runtime(MAPPED).margin_ramp == STEP == (0.004, 0.004)
  for curvature in (0.0, 0.001, 0.0025, 0.0035, 0.003999, 0.004, 0.005, 0.1):
    assert curvature_margin(curvature) == (1.23 if curvature >= 0.004 else 1.0)


@pytest.mark.parametrize('ramp', ((0.0035, 0.0025), (0.0, 0.003), (0.003, float('nan')), (0.003,), [0.0025, 0.0035], (0.003, 0.5)))
def test_an_invalid_margin_ramp_is_refused(ramp):
  with pytest.raises(ValueError):
    wanted(0.003, ramp)
