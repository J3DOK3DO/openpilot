"""The Accord 11G stops fighting a driver who steers against it, and only then."""

import math
from types import SimpleNamespace as NS

import pytest

from opendbc.car import DT_CTRL, gen_empty_fingerprint, structs
from opendbc.car.honda.interface import CarInterface
from opendbc.car.honda.values import CAR
from opendbc.car.vehicle_model import VehicleModel
from openpilot.selfdrive.controls.lib.lateral_controller_factory import create_lateral_controller
from openpilot.starpilot.lateral.accord_11g_yield import CONFIRM_TIME, FALL_TIME, HOLD_TORQUE, OUTPUT_MAX, PRESS_TORQUE, RISE_TIME, DriverYield
from openpilot.starpilot.lateral.controller_selection import ControllerMode

AGAINST = -1500.0


def run(rule, seconds, driver, output=1.0, lateral_accel=0.0):
  result = output
  for _ in range(round(seconds / DT_CTRL)):
    result = rule.limit(output, driver, lateral_accel, 1.0)
  return result


@pytest.mark.parametrize('side', [1.0, -1.0])
def test_it_eases_off_after_a_moment_and_comes_back(side):
  rule = DriverYield(DT_CTRL)
  assert run(rule, CONFIRM_TIME - 0.05, side * AGAINST, side) == side
  assert run(rule, RISE_TIME + 0.1, side * AGAINST, side) == pytest.approx(side * OUTPUT_MAX)
  assert OUTPUT_MAX < abs(run(rule, FALL_TIME / 2, 0.0, side)) < 1.0
  assert run(rule, FALL_TIME, 0.0, side) == side


def test_it_changes_smoothly():
  rule, previous = DriverYield(DT_CTRL), 1.0
  for driver in [AGAINST] * 150 + [0.0] * 150:
    output = rule.limit(1.0, driver, 0.0, 1.0)
    assert abs(output - previous) <= 0.6 * DT_CTRL / RISE_TIME + 1e-9
    previous = output


@pytest.mark.parametrize('driver', [0.0, 1500.0, -PRESS_TORQUE, float('nan')])
def test_it_leaves_other_steering_alone(driver):
  assert run(DriverYield(DT_CTRL), 2.0, driver) == 1.0


def test_a_lighter_push_keeps_it_going_but_does_not_start_it():
  rule, light = DriverYield(DT_CTRL), -(HOLD_TORQUE + PRESS_TORQUE) / 2
  assert run(rule, 2.0, light) == 1.0
  run(rule, 1.0, AGAINST)
  assert run(rule, 2.0, light) == pytest.approx(OUTPUT_MAX)


def test_a_small_output_is_not_changed_and_bends_keep_full_torque():
  assert run(DriverYield(DT_CTRL), 2.0, AGAINST, output=0.3) == 0.3
  for lateral_accel in (1.0, -1.8):
    assert run(DriverYield(DT_CTRL), 2.0, AGAINST, lateral_accel=lateral_accel) == 1.0


def controller(candidate, long_active=True):
  cp = CarInterface.get_params(candidate, gen_empty_fingerprint(), [], long_active, False, False)
  return cp, create_lateral_controller(cp, CarInterface(cp), DT_CTRL, mode=ControllerMode.STANDARD), VehicleModel(cp)


def drive(cp, lac, vm, *, seconds, driver, active=True, error_deg=40.0, speed=6.0):
  """Openpilot wants error_deg further left than where the driver holds the wheel."""
  cs = structs.CarState.new_message(vEgo=speed, steeringAngleDeg=0., steeringTorque=driver, steeringPressed=abs(driver) > PRESS_TORQUE)
  curvature = -vm.calc_curvature(math.radians(error_deg), speed, 0.)
  for _ in range(round(seconds / DT_CTRL)):
    steer, _, pid = lac.update(active, cs, vm, NS(angleOffsetDeg=0., roll=0.), False, curvature, False, cp.steerActuatorDelay)
  return steer, pid


def test_the_controller_eases_off_without_storing_up_a_push():
  cp, lac, vm = controller(CAR.HONDA_ACCORD_11G)
  before, _ = drive(cp, lac, vm, seconds=0.2, driver=0.0)
  assert before > OUTPUT_MAX
  eased, pid = drive(cp, lac, vm, seconds=2.0, driver=AGAINST)
  assert eased == pytest.approx(OUTPUT_MAX) and pid.output == pytest.approx(OUTPUT_MAX) and not pid.saturated
  integral = pid.i
  # A push below steeringPressed keeps it eased; the integrator must stay frozen then too.
  _, pid = drive(cp, lac, vm, seconds=2.0, driver=-(HOLD_TORQUE + PRESS_TORQUE) / 2)
  assert pid.i == pytest.approx(integral)
  after, _ = drive(cp, lac, vm, seconds=1.5, driver=0.0)
  assert after > OUTPUT_MAX
  assert drive(cp, lac, vm, seconds=0.1, driver=AGAINST, active=False)[0] == 0.0
  assert lac.driver_yield.amount == 0.0


def test_other_hondas_and_always_on_lateral():
  cp, lac, vm = controller(CAR.HONDA_ACCORD_11G, long_active=False)
  assert drive(cp, lac, vm, seconds=2.0, driver=AGAINST)[0] == pytest.approx(OUTPUT_MAX)
  _, other, _ = controller(CAR.HONDA_ACCORD)
  assert other.driver_yield is None
