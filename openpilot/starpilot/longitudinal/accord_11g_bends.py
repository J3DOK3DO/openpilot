"""Bend speed for the Accord 11G with openpilot longitudinal.

This car's power steering stops turning harder at about 2 m/s^2 of sideways acceleration, however large the steering
command is. The curve speed controller learns from the driver, who can steer past that, so in tighter bends it picked
speeds openpilot cannot hold. LATERAL_ACCEL keeps it below what the steering can do; where the driver has taught it a
lower speed, that still counts.

The model often sees a tight bend only 60 to 120 m ahead. From 85 km/h the planner's usual 0.5 m/s^2 is then too little
to reach the right speed in time, so for bends it may brake with up to BRAKE. It still starts easing off just as early.
"""
from dataclasses import dataclass

from opendbc.car.honda.values import CAR

LATERAL_ACCEL = 1.8  # m/s^2; measured steering limit at 70 to 100 km/h: 1.9 to 2.1
BRAKE = 1.2  # m/s^2; what upstream openpilot always allows for a lower cruise speed


@dataclass(frozen=True)
class BendLimits:
  lateral_accel: float
  brake: float


def bend_limits(cp) -> BendLimits | None:
  if getattr(cp, 'carFingerprint', None) != CAR.HONDA_ACCORD_11G or not cp.openpilotLongitudinalControl or cp.passive or cp.dashcamOnly:
    return None
  return BendLimits(LATERAL_ACCEL, BRAKE)
