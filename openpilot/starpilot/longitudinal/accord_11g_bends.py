"""Bend speed for the Accord 11G with openpilot longitudinal.

This car's power steering stops turning harder at about 2 m/s^2 of sideways acceleration, however large the steering
command is. The curve speed controller learns from the driver, who can steer past that, so in tighter bends it picked
speeds openpilot cannot hold. LATERAL_ACCEL keeps it below what the steering can do; where the driver has taught it a
lower speed, that still counts.

The model often sees a tight bend only 60 to 120 m ahead. From 85 km/h the planner's usual 0.5 m/s^2 is then too little
to reach the right speed in time, so for bends it may brake with up to BRAKE. It still starts easing off just as early.

Bends that tighten are often seen as wider than they turn out: in 12 hours of drive logs one in ten was over 1.25 to 1.5
times as sharp 50 to 70 m further on. The controller allows for that with a 23% margin, but only from a curvature of 0.004,
in one step: in one recorded bend the wanted speed fell from 78 to 69 km/h at once, well into the bend, and the car braked
with BRAKE. MARGIN_RAMP brings the margin in earlier and gradually.
"""
from dataclasses import dataclass

from opendbc.car.honda.values import CAR

LATERAL_ACCEL = 1.8  # m/s^2; measured steering limit at 70 to 100 km/h: 1.9 to 2.1
BRAKE = 1.2  # m/s^2; what upstream openpilot always allows for a lower cruise speed
MARGIN_RAMP = (0.0025, 0.0035)  # 1/m; no margin below, full margin above


@dataclass(frozen=True)
class BendLimits:
  lateral_accel: float
  brake: float
  margin_ramp: tuple[float, float]


def bend_limits(cp) -> BendLimits | None:
  if getattr(cp, 'carFingerprint', None) != CAR.HONDA_ACCORD_11G or not cp.openpilotLongitudinalControl or cp.passive or cp.dashcamOnly:
    return None
  return BendLimits(LATERAL_ACCEL, BRAKE, MARGIN_RAMP)
