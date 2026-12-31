"""The Accord 11G coasts behind a slower car while that is enough, and brakes as before when it is not."""

from types import SimpleNamespace as NS

import pytest

from opendbc.car.honda.values import CAR
from openpilot.selfdrive.controls.lib import longitudinal_planner
from openpilot.selfdrive.controls.lib.longitudinal_planner import LongitudinalPlanner
from openpilot.starpilot.longitudinal.accord_11g_coast_first import COASTING, RELEASE_JERK, coast_first
from openpilot.starpilot.longitudinal.tests.test_accord_11g_bends import DT, Inputs, car
from openpilot.starpilot.longitudinal.tests.test_cruise_ceiling import messages

V = 100 / 3.6


def lead(gap=60.0, slower=3.0, accel=0.0, present=True, v_ego=V):
  return NS(present=present, dRel=gap, vLead=v_ego - slower, aLeadK=accel)


def held(target=-0.9, previous=COASTING, v_ego=V, signaling=False, other=None, **kwargs):
  leads = (lead(v_ego=v_ego, **kwargs), other or lead(present=False))
  return coast_first(target, previous, v_ego, leads, DT, signaling=signaling)


def test_it_coasts_while_that_is_enough():
  assert held() == pytest.approx(COASTING)
  assert held(target=-0.5) == pytest.approx(COASTING)


@pytest.mark.parametrize('target', [1.0, 0.0, -0.3, COASTING])
def test_speeding_up_and_coasting_pass_through(target):
  assert held(target=target) == target


@pytest.mark.parametrize('kwargs', [
  {'signaling': True}, {'present': False}, {'v_ego': 50 / 3.6}, {'gap': V}, {'slower': 8.0}, {'accel': -2.5}, {'target': -1.6}, {'target': -3.5},
  {'other': lead(gap=45.0, slower=8.0)}, {'other': lead(accel=float('nan'))}, {'gap': float('nan')}, {'slower': float('nan')},
  {'previous': float('nan')},
])
def test_it_gives_way(kwargs):
  target = kwargs.pop('target', -0.9)
  assert held(target=target, **kwargs) == target


def test_it_never_brakes_more_and_never_less_than_coasting():
  for target in (-3.0, -1.4, -1.1, -0.7, -0.46, -0.2, 0.5):
    for previous in (-3.0, -0.8, 0.0, 1.0):
      for gap in (5.0, 30.0, 35.0, 45.0, 60.0, 120.0):
        for slower in (-3.0, 0.0, 2.0, 4.0, 6.0, 15.0):
          assert target <= held(target=target, previous=previous, gap=gap, slower=slower) <= max(target, COASTING)


def test_more_need_never_means_less_braking():
  for values, name in (((0.0, 2.0, 4.0, 5.0, 6.0, 9.0), 'slower'), ((90.0, 60.0, 45.0, 38.0, 34.0, 25.0), 'gap'), ((0.0, -0.3, -0.8, -1.5, -3.0), 'accel')):
    seen = [held(**{name: value}) for value in values]
    assert seen == sorted(seen, reverse=True)
    assert seen[0] == pytest.approx(COASTING) and seen[-1] == -0.9


def test_it_lets_go_of_braking_gradually():
  assert held(target=-0.95, previous=-0.8) == pytest.approx(-0.8 + RELEASE_JERK * DT)
  assert held(target=-0.95, previous=-2.0) == -0.95


def approach(monkeypatch, coast, *, slower, gap, v0=V, lead_accel=lambda t: 0.0, seconds=40.0, cp=None, e2e=None, **state):
  """Come up behind a simulated car with the whole planner; returns speed, acceleration and gap over time."""
  if not coast:
    monkeypatch.setattr(longitudinal_planner, 'coast_first', lambda target, *_, **__: target)
  planner = LongitudinalPlanner(cp or car(), init_v=v0)
  v, v_lead, a, out = v0, v0 - slower, 0.0, []
  for n in range(1, int(seconds / DT)):
    now, a_lead = n * 50_000_000, lead_accel(n * DT) if v_lead > 0.1 else 0.0
    fields, _ = messages()
    fields['carControl'].longActive = True
    fields['carState'].vCruise = 100.0
    fields['carState'].vEgo, fields['carState'].aEgo = v, a
    for name, value in state.items():
      setattr(fields['carState'], name, value)
    if e2e is not None:
      fields['selfdriveState'].experimentalMode = True
      fields['modelV2'].action.desiredAcceleration = e2e
    one = fields['radarState'].leadOne
    one.present, one.modelProb = True, 0.95
    one.dRel, one.vLead, one.vLeadK, one.vRel, one.aLeadK = gap, v_lead, v_lead, v_lead - v, a_lead
    planner.update(Inputs(fields, now))
    a += (float(planner.output_a_target) - a) * DT / 0.3
    v = max(v + a * DT, 0.0)
    v_lead = max(v_lead + a_lead * DT, 0.0)
    gap += (v_lead - v) * DT
    out.append((v, a, gap))
  monkeypatch.undo()
  return zip(*out, strict=True)


def test_the_planner_coasts_up_to_a_slower_car(monkeypatch):
  speed, accel, gaps = approach(monkeypatch, True, slower=4.5, gap=60.0)
  _, other_accel, other_gaps = approach(monkeypatch, False, slower=4.5, gap=60.0)
  assert min(other_accel) < -0.6
  assert min(accel) > COASTING - 0.05
  assert min(gaps) > 1.1 * (V - 4.5)
  assert gaps[-1] == pytest.approx(other_gaps[-1], abs=2.0)
  assert speed[-1] == pytest.approx(V - 4.5, abs=0.5)


@pytest.mark.parametrize('slower, gap, brake', [(12.0, 80.0, 0.0), (0.0, 45.0, -3.0), (5.0, 60.0, -2.0), (20.0, 120.0, -1.0)])
def test_the_planner_keeps_its_room_when_braking_is_needed(monkeypatch, slower, gap, brake):
  def brakes(t):
    return brake if 3.0 < t < 8.0 else 0.0
  _, accel, gaps = approach(monkeypatch, True, slower=slower, gap=gap, lead_accel=brakes, seconds=15.0)
  _, other_accel, other_gaps = approach(monkeypatch, False, slower=slower, gap=gap, lead_accel=brakes, seconds=15.0)
  planned = 1.25 * (V - slower) + 6.0  # where the planner itself wants to end up
  assert min(gaps) > min(min(other_gaps) - 1.0, planned)
  assert min(accel) > min(other_accel) - 0.3


def test_the_model_can_still_brake_in_experimental_mode(monkeypatch):
  _, accel, _ = approach(monkeypatch, True, slower=5.0, gap=60.0, seconds=5.0, e2e=-1.5)
  assert min(accel) < -1.3


@pytest.mark.parametrize('kwargs', [{'cp': car(CAR.HONDA_CIVIC_2022)}, {'leftBlinker': True}])
def test_other_cars_and_signaling_keep_the_normal_braking(monkeypatch, kwargs):
  _, accel, _ = approach(monkeypatch, True, slower=5.0, gap=60.0, seconds=10.0, **kwargs)
  _, other, _ = approach(monkeypatch, False, slower=5.0, gap=60.0, seconds=10.0, **kwargs)
  assert accel == other
  assert min(accel) < -0.6
