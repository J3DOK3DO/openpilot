"""The Accord 11G closes the gap to a car it already follows gently, and never brakes less for it."""

from types import SimpleNamespace as NS

import pytest

from opendbc.car.honda.values import CAR
from opendbc.car.toyota.interface import CarInterface as Toyota
from opendbc.car.toyota.values import CAR as TOYOTA
from openpilot.selfdrive.controls.lib.longitudinal_planner import LongitudinalPlanner
from openpilot.starpilot.longitudinal.accord_11g_catch_up import CATCH_UP, EASE_JERK, gentle_catch_up, supported
from openpilot.starpilot.longitudinal.tests.test_accord_11g_bends import DT, Inputs, car
from openpilot.starpilot.longitudinal.tests.test_cruise_ceiling import messages

V = 100 / 3.6


def lead(gap_s=1.5, faster=0.0, accel=0.0, present=True, v_ego=V):
  return NS(present=present, dRel=gap_s * v_ego, vLead=v_ego + faster, aLeadK=accel)


def held(target=1.0, previous=CATCH_UP, v_ego=V, signaling=False, **kwargs):
  return gentle_catch_up(target, previous, v_ego, lead(v_ego=v_ego, **kwargs), DT, signaling=signaling)


def test_only_the_accord_11g_with_openpilot_longitudinal():
  assert supported(car()) and LongitudinalPlanner(car()).gentle_catch_up
  for cp in (car(openpilotLongitudinalControl=False), car(dashcamOnly=True), car(passive=True), car(CAR.HONDA_ACCORD), car(CAR.HONDA_CIVIC_2022),
             car(TOYOTA.TOYOTA_COROLLA_TSS2, Toyota)):
    assert not supported(cp) and not LongitudinalPlanner(cp).gentle_catch_up
  assert not supported(NS())


def test_it_limits_closing_the_gap_but_not_keeping_pace():
  assert held() == pytest.approx(CATCH_UP)
  assert held(accel=0.5, previous=0.7) == pytest.approx(CATCH_UP + 0.5)
  assert held(target=0.1) == 0.1


@pytest.mark.parametrize('kwargs', [
  {'signaling': True}, {'present': False}, {'gap_s': 5.0}, {'faster': 5.0}, {'v_ego': 50 / 3.6}, {'accel': float('nan')},
])
def test_it_gives_way(kwargs):
  assert held(previous=1.0, **kwargs) == 1.0


def test_coasting_and_braking_pass_through():
  for target in (0.0, -0.05, -1.0, -3.5):
    for previous in (-2.0, 0.0, 1.0):
      assert held(target=target, previous=previous) == target


def test_it_builds_up_and_takes_back_smoothly():
  previous, seen = -1.0, []
  for _ in range(60):
    previous = held(previous=previous)
    seen.append(previous)
  assert seen[0] == pytest.approx(CATCH_UP * DT)
  assert seen[-1] == pytest.approx(CATCH_UP)
  assert held(target=1.5, previous=1.0) == pytest.approx(1.0 - EASE_JERK * DT)


def follow(cp, *, v0=V, gap_s, lead_accel=lambda t: 0.0, seconds=40.0, e2e=False, signaling=False):
  """Follow a simulated car with the whole planner; returns speed, acceleration and gap in seconds over time."""
  planner = LongitudinalPlanner(cp, init_v=v0)
  v = v_lead = v0
  gap, a, out = gap_s * v0, 0.0, []
  for n in range(1, int(seconds / DT)):
    now, a_lead = n * 50_000_000, lead_accel(n * DT)
    fields, _ = messages()
    fields['carControl'].longActive = True
    fields['carState'].vCruise = 130.0
    fields['carState'].vEgo, fields['carState'].aEgo = v, a
    fields['carState'].leftBlinker = signaling
    if e2e:
      fields['selfdriveState'].experimentalMode = True
      fields['modelV2'].action.desiredAcceleration = 1.5
    one = fields['radarState'].leadOne
    one.present, one.modelProb = True, 0.95
    one.dRel, one.vLead, one.vLeadK, one.vRel, one.aLeadK = gap, v_lead, v_lead, v_lead - v, a_lead
    planner.update(Inputs(fields, now))
    a += (float(planner.output_a_target) - a) * DT / 0.3
    v += a * DT
    v_lead += a_lead * DT
    gap += (v_lead - v) * DT
    out.append((v, a, gap / v))
  return zip(*out, strict=True)


@pytest.mark.parametrize('e2e', [False, True])
def test_the_planner_closes_a_gap_gently_and_does_close_it(e2e):
  _, accel, gaps = follow(car(), gap_s=2.6, e2e=e2e)
  _, other_accel, other_gaps = follow(car(CAR.HONDA_CIVIC_2022), gap_s=2.6, e2e=e2e)
  assert max(accel) < CATCH_UP + 0.02
  assert max(other_accel) > CATCH_UP + 0.15
  assert min(accel) > min(other_accel)  # and it needs less slowing down afterwards
  assert gaps[-1] == pytest.approx(other_gaps[-1], abs=0.25)


def test_the_planner_keeps_pace_with_a_car_speeding_up():
  def speeds_up(t):
    return 1.0 if 3.0 < t < 15.0 else 0.0
  speed, _, gaps = follow(car(), v0=65 / 3.6, gap_s=1.7, lead_accel=speeds_up, seconds=25.0)
  _, _, other_gaps = follow(car(CAR.HONDA_CIVIC_2022), v0=65 / 3.6, gap_s=1.7, lead_accel=speeds_up, seconds=25.0)
  assert speed[-1] > 105 / 3.6
  assert max(gaps) < max(other_gaps) + 0.3  # with a fixed limit it would fall back several seconds


def test_the_planner_brakes_just_as_hard_and_early():
  def brakes(t):
    return -3.0 if 5.0 < t < 9.0 else 0.0
  _, accel, gaps = follow(car(), gap_s=1.8, lead_accel=brakes, seconds=15.0)
  _, other_accel, other_gaps = follow(car(CAR.HONDA_CIVIC_2022), gap_s=1.8, lead_accel=brakes, seconds=15.0)
  assert min(gaps) >= min(other_gaps) - 0.02
  assert min(accel) == pytest.approx(min(other_accel), abs=0.3)


def test_signaling_to_pass_restores_the_normal_acceleration():
  _, accel, _ = follow(car(), gap_s=2.6, seconds=5.0, signaling=True)
  assert max(accel) > CATCH_UP + 0.15
