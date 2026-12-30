"""Gentle catch-up behind a car for the Accord 11G with openpilot longitudinal.

At road speed the planner closes a small gap briskly, arrives a little too fast, eases off and starts again. Here the
car still keeps pace when the car ahead speeds up, but it may only add CATCH_UP on top of that to close the gap. Only
speeding up is limited: coasting and braking always pass through unchanged, and the limit itself never asks for them.

The limit gives way when more is really needed: below road speed, when the car ahead is already clearly faster, when it
is far ahead, and while the driver signals (to change lanes or pass).
"""
import math

import numpy as np

from opendbc.car.honda.values import CAR

CATCH_UP = 0.2  # m/s^2 on top of the acceleration of the car ahead
FULL_ACCEL = 2.0  # m/s^2; the planner's own maximum, so no limit
SPEED = (50 / 3.6, 60 / 3.6)  # m/s; no limit below the first, full limit above the second
PULLING_AWAY = (2.0, 5.0)  # m/s faster than us; the limit fades out between these
GAP = (3.0, 5.0)  # s behind the car ahead; the limit fades out between these
RISE_TIME = 1.0  # s to build up to the limit
EASE_JERK = 0.5  # m/s^3; how fast the limit takes back acceleration that was already there


def supported(cp) -> bool:
  return bool(getattr(cp, 'carFingerprint', None) == CAR.HONDA_ACCORD_11G and cp.openpilotLongitudinalControl and
              not (cp.passive or cp.dashcamOnly))


def gentle_catch_up(target: float, previous: float, v_ego: float, lead, dt: float, *, signaling: bool) -> float:
  """Hold target to a gentle acceleration while following lead. previous is the last commanded acceleration."""
  if signaling or not lead.present or not target > 0. or v_ego <= SPEED[0]:
    return target
  if not all(math.isfinite(value) for value in (previous, lead.dRel, lead.vLead, lead.aLeadK)):
    return target
  release = max(np.interp(v_ego, SPEED, (1., 0.)), np.interp(lead.vLead - v_ego, PULLING_AWAY, (0., 1.)),
                np.interp(lead.dRel / v_ego, GAP, (0., 1.)))
  allowed = min(CATCH_UP + max(lead.aLeadK, 0.), FULL_ACCEL)
  allowed += float(release) * (FULL_ACCEL - allowed)
  allowed = min(allowed, max(previous, 0.) + allowed / RISE_TIME * dt)
  return min(target, max(allowed, previous - EASE_JERK * dt))
