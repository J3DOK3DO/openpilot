"""Ease the Accord 11G's steering off while the driver steers against it.

The angle controller keeps pulling toward its own path, up to full torque, while the driver steers around something.
This is the rule StarPilot already uses on the Corolla TSS2 (corolla_tss2_policy.py): once the driver has steered against
the output for CONFIRM_TIME, the output is held to OUTPUT_MAX, and it returns after the driver lets go. In a real bend
the full torque stays available, so a hand resting on the wheel cannot make the car run wide.
"""
import math

import numpy as np

from opendbc.car.honda.values import CAR

PRESS_TORQUE = 600.  # driver torque that counts as steering against it; the car's own steeringPressed level
HOLD_TORQUE = 360.  # once it has started, this much keeps it going
CONFIRM_TIME = 0.3  # s
RISE_TIME = 0.4  # s
FALL_TIME = 1.0  # s
OUTPUT_MAX = 0.4  # of full torque
BEND = (0.6, 1.0)  # m/s^2 of requested sideways acceleration; the rule fades out between these


def supported(cp) -> bool:
  return getattr(cp, 'carFingerprint', None) == CAR.HONDA_ACCORD_11G


class DriverYield:
  def __init__(self, dt: float):
    self.dt = dt
    self.reset()

  def reset(self) -> None:
    self.opposing_time = 0.
    self.amount = 0.

  def limit(self, output: float, driver_torque: float, lateral_accel: float, steer_max: float) -> float:
    """Return output, held lower while the driver steers against it. Both torques are positive to the left."""
    threshold = HOLD_TORQUE if self.opposing_time > 0. or self.amount > 0. else PRESS_TORQUE
    opposing = math.isfinite(driver_torque) and abs(driver_torque) > threshold and driver_torque * output < 0.
    self.opposing_time = self.opposing_time + self.dt if opposing else 0.
    if self.opposing_time >= CONFIRM_TIME:
      self.amount = min(self.amount + self.dt / RISE_TIME, 1.)
    else:
      self.amount = max(self.amount - self.dt / FALL_TIME, 0.)
    straight = float(np.interp(abs(lateral_accel), BEND, (1., 0.)))
    limit = steer_max * (1. - (1. - OUTPUT_MAX) * self.amount * straight)
    return min(max(output, -limit), limit)
