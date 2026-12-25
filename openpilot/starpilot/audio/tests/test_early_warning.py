from types import SimpleNamespace as NS
from unittest.mock import patch

import pytest

from opendbc.car import gen_empty_fingerprint
from opendbc.car.honda.interface import CarInterface
from opendbc.car.honda.values import CAR
from openpilot.cereal import messaging
from openpilot.selfdrive.controls.lib.longitudinal_planner import LongitudinalPlanner
from openpilot.selfdrive.selfdrived.events import ET, AlertStatus, AudibleAlert, ImmediateDisableAlert, Priority, VisualAlert
from openpilot.starpilot.audio.departure_alert import departure_alerts
from openpilot.starpilot.audio.early_warning import ALERT_TYPE, KIND, SERVICE, EarlyWarningDelivery, EarlyWarningSource
from openpilot.starpilot.longitudinal.early_slowing import WARN_AFTER
from openpilot.starpilot.longitudinal.tests.test_cruise_ceiling import V_EGO, messages
from openpilot.starpilot.longitudinal.tests.test_early_slowing import CAMERA, DT, OBJECT, SM, V, ready, run

MS = 1_000_000
T0 = 100_000 * MS


def warned(policy, seconds, **sign):
  """seconds after which the policy asks for a warning, or None"""
  for i in range(round(seconds / DT)):
    run(policy, DT, **sign)
    if policy.warning:
      return (i + 1) * DT
  return None


@pytest.mark.parametrize('sign', [CAMERA, OBJECT])
def test_a_lone_sign_has_to_last(sign):
  assert warned(ready(), 2.0, **sign) == pytest.approx(WARN_AFTER)
  policy = ready()
  assert warned(policy, WARN_AFTER - DT, **sign) is None and policy.slowing
  assert warned(policy, 5.0) is None


def test_both_signs_warn_as_soon_as_it_slows():
  assert warned(ready(), 2.0, **CAMERA, **OBJECT) == pytest.approx(0.15)
  policy = ready()
  run(policy, 0.3, **OBJECT)
  assert not policy.warning
  assert warned(policy, 1.0, **CAMERA, **OBJECT) == pytest.approx(DT)


def test_one_warning_per_slowdown_and_none_without_one():
  policy = ready()
  assert warned(policy, 2.0, **OBJECT)
  run(policy, 0.2)
  assert policy.slowing and policy.warning  # a gap in the sign is not a new warning
  run(policy, 1.0)
  assert not policy.warning
  assert warned(ready(), 5.0, **CAMERA, lead_present=True) is None
  assert warned(ready(), 5.0, **CAMERA, active=False) is None
  assert warned(ready(), 5.0, **(CAMERA | {'v_ego': 15.0, 'v_lead': 5.0})) is None


def test_source_keeps_one_time_for_three_seconds():
  source, out = EarlyWarningSource(), []
  for i in range(200):
    out.append(source.sample(10 <= i < 150, T0 + i * 50 * MS))
  assert out[:10] == [(0, 0)] * 10
  assert out[10:70] == [(KIND, T0 + 500 * MS)] * 60
  assert out[70:] == [(0, 0)] * 130
  assert source.sample(True, T0 + 20_000 * MS) == (KIND, T0 + 20_000 * MS)
  assert source.sample(True, T0) == (0, 0)  # model time went back


def plan(kind=KIND, since=T0, stamp=T0, healthy=True):
  msg = messaging.new_message(SERVICE)
  value = msg.starpilotLongitudinalPlan
  value.version, value.departureAlertKind, value.departureAlertMonoTime = 1, kind, since
  sm = SM({SERVICE: value})
  sm.logMonoTime = {SERVICE: stamp}
  sm.all_checks = lambda services: healthy
  return sm


def shown(delivery, sm, now=T0 + 10 * MS, enabled=True, gas=False, brake=False):
  return delivery.sample(sm, NS(gasPressed=gas, brakePressed=brake), enabled=enabled, now_ns=now)


def test_alert_wording_and_rank():
  alert = shown(EarlyWarningDelivery(), plan())
  assert (alert.alert_text_1, alert.alert_text_2) == ("Slow Traffic", "Be ready to brake")
  assert alert.audible_alert == AudibleAlert.prompt and alert.alert_status == AlertStatus.userPrompt
  assert Priority.LOW < alert.priority < Priority.HIGH and alert.visual_alert == VisualAlert.none


@pytest.mark.parametrize('change', [{'kind': 0, 'since': 0}, {'kind': 1}, {'kind': 2}, {'healthy': False}, {'since': T0 + 1000 * MS},
                                    {'since': T0 - 3000 * MS}, {'stamp': T0 - 300 * MS}, {'stamp': T0 + 1000 * MS}])
def test_other_or_stale_messages_show_nothing(change):
  assert shown(EarlyWarningDelivery(), plan(**change)) is None


@pytest.mark.parametrize('act', [{'gas': True}, {'brake': True}, {'enabled': False}])
def test_the_driver_acting_retires_it_for_good(act):
  delivery = EarlyWarningDelivery()
  assert shown(delivery, plan())
  assert shown(delivery, plan(), **act) is None
  assert shown(delivery, plan()) is None
  assert shown(delivery, plan(since=T0 + 5 * MS))  # the next one is new


def test_departure_alerts_ignore_it():
  cs = NS(canValid=True, canTimeout=False, standstill=True, gasPressed=False, gearShifter='drive')
  assert departure_alerts(plan(), cs, enabled=(True, True), now_ns=T0 + 10 * MS, car_ns=T0, car_valid=True) == []


def published(alpha=True, seconds=6.0, **state):
  """What the real planner sends while the camera model weakly sees a slower car from 1.5 s on."""
  planner = LongitudinalPlanner(CarInterface.get_params(CAR.HONDA_ACCORD_11G, gen_empty_fingerprint(), [], alpha, False, False), init_v=V_EGO)
  data, _ = messages()
  data = SM(data | {'radarTracks': messaging.new_message('radarTracks').radarTracks})
  data.all_checks = lambda *_: True
  data['carControl'].longActive = True
  for key, value in state.items():
    setattr(data['carState'], key, value)
  lead = data['modelV2'].init('leadsV3', 1)[0]
  lead.x, lead.v = [120.0], [V_EGO - 6.0]
  out = []
  for frame in range(round(seconds / DT)):
    data.logMonoTime = dict.fromkeys(data, T0 + frame * 50 * MS)
    lead.prob = 0.3 if frame * DT >= 1.5 else 0.0
    planner.update(data)
    sent = {}
    planner.publish(data, NS(send=lambda name, event, sent=sent: sent.__setitem__(name, event)))
    value = sent[SERVICE].starpilotLongitudinalPlan
    out.append((value.departureAlertKind, value.departureAlertMonoTime))
  return out


def test_the_real_planner_sends_it():
  assert V > V_EGO > 70 / 3.6
  out = published()
  first = next(i for i, x in enumerate(out) if x[0])
  assert first * DT == pytest.approx(1.5 + WARN_AFTER, abs=2 * DT)
  assert set(out[first:first + 60]) == {(KIND, T0 + first * 50 * MS)} and set(out[first + 60:]) == {(0, 0)}


@pytest.mark.parametrize('quiet', [{'alpha': False}, {'gasPressed': True}, {'brakePressed': True}, {'leftBlinker': True}])
def test_the_real_planner_stays_quiet(quiet):
  assert set(published(**quiet)) == {(0, 0)}


def test_selfdrived_shows_it_below_takeover_requests():
  from openpilot.common.prefix import OpenpilotPrefix
  from openpilot.selfdrive.selfdrived.selfdrived import SelfdriveD
  with OpenpilotPrefix():
    sd = SelfdriveD(CP=CarInterface.get_params(CAR.HONDA_ACCORD_11G, gen_empty_fingerprint(), [], True, False, False))
    now = T0
    value = plan()[SERVICE].as_reader()

    def tick(kind=KIND, brake=False, extra=()):
      nonlocal now
      now += 10 * MS
      sd.sm.frame += 1
      sd.enabled = sd.active = True
      message = value.as_builder()
      message.departureAlertKind = kind
      sd.sm.data[SERVICE] = message
      for health in (sd.sm.alive, sd.sm.valid, sd.sm.freq_ok):
        health[SERVICE] = True
      sd.sm.logMonoTime[SERVICE] = now - 5 * MS
      sd.events.clear()
      sd.state_machine.current_alert_types = [ET.PERMANENT]
      cs = NS(gearShifter='drive', steeringPressed=False, canValid=True, canTimeout=False, vEgo=25., standstill=False,
              gasPressed=False, brakePressed=brake)
      with (patch('openpilot.selfdrive.selfdrived.selfdrived.time.monotonic_ns', return_value=now),
            patch.object(sd.events, 'create_alerts', side_effect=lambda types, *_: list(extra) if ET.PERMANENT in types else [])):
        sd.update_alerts(cs)
      return sd.AM.current_alert

    assert tick(kind=0).alert_type != ALERT_TYPE
    seen = [tick() for _ in range(200)]
    assert all(a.alert_type == ALERT_TYPE and a.audible_alert == AudibleAlert.prompt for a in seen)
    critical = ImmediateDisableAlert("test")
    critical.alert_type, critical.event_type = 'test/immediateDisable', ET.IMMEDIATE_DISABLE
    assert tick(extra=[critical]).alert_type == 'test/immediateDisable'
    sd.AM.alerts.clear()
    assert tick().alert_type == ALERT_TYPE
    assert tick(brake=True).alert_type != ALERT_TYPE
    assert tick().alert_type != ALERT_TYPE
