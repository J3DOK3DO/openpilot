"""Coasting before braking behind a slower car for the Accord 11G with openpilot longitudinal.

At road speed the planner brakes to rebuild its chosen gap even when lifting off would be enough to stay well clear.
Here braking for the car ahead is held at COASTING while little braking is really needed to end up behind it. This is
only a limit on the braking the planner already chose: it never brakes more and never speeds up.

The limit gives way as soon as more is needed: when the braking needed rises, when the gap gets short, when the planner
asks for firm braking, below road speed and while the driver signals. It also lets go of braking gradually.
"""
import math

import numpy as np

from openpilot.starpilot.longitudinal.accord_11g_catch_up import SPEED

COASTING = -0.45  # m/s^2; about what the car does by itself with both pedals released
NEEDED = (0.35, 0.6)  # m/s^2 of braking needed; full limit below the first, no limit above the second
GAP = (1.0, 1.3)  # s behind the car ahead; no limit below the first, full limit above the second
FIRM = (-1.6, -1.0)  # m/s^2 asked by the planner; no limit below the first, full limit above the second
KEEP_TIME, KEEP_DISTANCE = 1.1, 6.0  # s and m that must be left once we are as slow as the car ahead
LOOK_AHEAD = 2.0  # s; the car ahead is assumed to keep braking this long
RELEASE_JERK = 1.5  # m/s^3; how fast the limit may let go of braking that was already there


def braking_needed(v_ego: float, lead) -> float:
  """Steady braking that brings us to the speed of the car ahead with the wanted room left."""
  closing = v_ego - lead.vLead + LOOK_AHEAD * max(-lead.aLeadK, 0.)
  room = lead.dRel - KEEP_TIME * lead.vLead - KEEP_DISTANCE
  return max(closing, 0.)**2 / (2. * max(room, 0.5))


def coast_first(target: float, previous: float, v_ego: float, leads, dt: float, *, signaling: bool) -> float:
  """Hold target at coasting while that is enough behind every lead. previous is the last commanded acceleration."""
  present = [lead for lead in leads if lead.present]
  if signaling or not present or not target < COASTING or v_ego <= SPEED[0]:
    return target
  if not all(math.isfinite(value) for value in (target, previous, v_ego)) or \
     not all(math.isfinite(value) for lead in present for value in (lead.dRel, lead.vLead, lead.aLeadK)):
    return target
  share = float(np.interp(v_ego, SPEED, (0., 1.)) * np.interp(target, FIRM, (0., 1.)))
  for lead in present:
    share = min(share, float(np.interp(braking_needed(v_ego, lead), NEEDED, (1., 0.)) * np.interp(lead.dRel / v_ego, GAP, (0., 1.))))
  limited = target + share * (COASTING - target)
  return max(target, min(limited, previous + RELEASE_JERK * dt))
