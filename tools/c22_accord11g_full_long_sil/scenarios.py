"""Deterministic synthetic frames. Values are illustrative, never measured."""
from dataclasses import replace
from .contract import PERIOD_NS, SERVICES, Sample

START_NS = 10_000_000_000


def frame(name: str, index: int, **changes) -> Sample:
  stamp = START_NS + index * PERIOD_NS
  return replace(Sample(name=name, tick_ns=stamp, stamps=dict.fromkeys(SERVICES, stamp),
                        speed_mps=25.0), **changes)


def cases() -> dict[str, tuple[Sample, ...]]:
  return {
    'highway_free_flow': tuple(frame('highway_free_flow', i) for i in range(1, 9)),
    'stable_lead': tuple(frame('stable_lead', i, lead_m=55., lead_speed_mps=24.) for i in range(1, 9)),
    'slowing_cut_in': tuple(frame('slowing_cut_in', i, lead_m=max(18., 65. - i * 5.),
                                  lead_speed_mps=max(8., 25. - i * 2.)) for i in range(1, 9)),
    'lead_loss': tuple(frame('lead_loss', i, lead_m=45. if i < 5 else None,
                             lead_speed_mps=20. if i < 5 else 0.) for i in range(1, 9)),
    'model_stop_brake': (frame('model_stop_brake', 1, model_stop=True, stop_distance_m=30.),
                         frame('model_stop_brake', 2, model_stop=True, brake=True)),
    'stop_go': tuple(frame('stop_go', i, speed_mps=0. if i < 4 else min(5., (i - 3) * .5),
                           accel_mps2=0., cruise_kph=30.) for i in range(1, 9)),
    'stale_radar_can': (frame('stale_radar_can', 1),
                        frame('stale_radar_can', 2, stamps={**frame('x', 2).stamps, 'radarState': START_NS - 1}),
                        frame('stale_radar_can', 3, can_timeout=True), frame('stale_radar_can', 4)),
    'stock_aeb': (frame('stock_aeb', 1), frame('stock_aeb', 2, aeb=True), frame('stock_aeb', 3)),
    'disengagement': (frame('disengagement', 1), frame('disengagement', 2, engaged=False),
                      frame('disengagement', 3)),
    'low_speed': tuple(frame('low_speed', i, speed_mps=.5, cruise_kph=30.) for i in range(1, 6)),
    'solver_error': (frame('solver_error', 1), frame('solver_error', 2, solver_fault=True),
                     frame('solver_error', 3)),
    'rapid_grade': tuple(frame('rapid_grade', i, pitch_rad=(.12 if i % 2 else -.12)) for i in range(1, 9)),
  }
