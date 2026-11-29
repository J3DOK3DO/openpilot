"""Strict input admission before any planner or controller calculation."""
from dataclasses import dataclass
import math

SERVICES = ('modelV2', 'radarState', 'carState', 'controlsState',
            'selfdriveState', 'carControl', 'vehicleParameters')
PERIOD_NS = 50_000_000
MAX_AGE_NS = 100_000_000


@dataclass(frozen=True)
class Sample:
  name: str
  tick_ns: int
  stamps: dict[str, int]
  speed_mps: float
  accel_mps2: float = 0.0
  cruise_kph: float = 90.0
  lead_m: float | None = None
  lead_speed_mps: float = 0.0
  model_stop: bool = False
  brake: bool = False
  gas: bool = False
  aeb: bool = False
  fcw: bool = False
  engaged: bool = True
  can_valid: bool = True
  can_timeout: bool = False
  solver_fault: bool = False
  pitch_rad: float = 0.0
  stop_distance_m: float | None = None
  invalid_service: str | None = None
  roll_rad: float = 0.0
  steering_angle_deg: float = 0.0
  angle_offset_deg: float = 0.0


def admit(sample: Sample, last_tick_ns: int | None, last_stamps: dict[str, int] | None = None) -> str | None:
  if type(sample.name) is not str or not sample.name or len(sample.name) > 64:
    return 'invalid_name'
  if type(sample.tick_ns) is not int or sample.tick_ns <= 0:
    return 'invalid_tick'
  if last_tick_ns is not None and sample.tick_ns <= last_tick_ns:
    return 'nonmonotonic_tick'
  if type(sample.stamps) is not dict or set(sample.stamps) != set(SERVICES):
    return 'missing_service'
  if sample.invalid_service is not None:
    if sample.invalid_service not in SERVICES:
      return 'invalid_service_name'
    return f'invalid_{sample.invalid_service}'
  for name in SERVICES:
    stamp = sample.stamps[name]
    if type(stamp) is not int or stamp <= 0 or stamp > sample.tick_ns or sample.tick_ns - stamp > MAX_AGE_NS:
      return f'stale_{name}'
    if last_stamps is not None and stamp <= last_stamps.get(name, 0):
      return f'repeated_{name}'
  if max(sample.stamps.values()) - min(sample.stamps.values()) > MAX_AGE_NS:
    return 'incoherent_stamps'
  values = (sample.speed_mps, sample.accel_mps2, sample.cruise_kph,
            sample.lead_speed_mps, sample.pitch_rad, sample.roll_rad,
            sample.steering_angle_deg, sample.angle_offset_deg)
  if any(type(v) not in (int, float) or not math.isfinite(v) for v in values):
    return 'nonfinite_input'
  if not (0 <= sample.speed_mps <= 70 and -10 <= sample.accel_mps2 <= 10 and
          0 < sample.cruise_kph <= 160 and 0 <= sample.lead_speed_mps <= 70 and
          abs(sample.pitch_rad) <= .3 and abs(sample.roll_rad) <= .3 and
          abs(sample.steering_angle_deg) <= 720 and abs(sample.angle_offset_deg) <= 20):
    return 'out_of_range'
  if sample.lead_m is not None and (type(sample.lead_m) not in (int, float) or
                                    not math.isfinite(sample.lead_m) or not 0 < sample.lead_m <= 500):
    return 'invalid_lead'
  if sample.stop_distance_m is not None and (type(sample.stop_distance_m) not in (int, float) or
                                             not math.isfinite(sample.stop_distance_m) or not 0 <= sample.stop_distance_m <= 500):
    return 'invalid_stop_distance'
  if any(type(flag) is not bool for flag in (sample.model_stop, sample.brake, sample.gas, sample.aeb,
                                             sample.fcw, sample.engaged, sample.can_valid,
                                             sample.can_timeout, sample.solver_fault)):
    return 'invalid_flag'
  if not sample.can_valid or sample.can_timeout:
    return 'can_fault'
  if sample.brake or sample.gas:
    return 'driver_override'
  if sample.aeb or sample.fcw:
    return 'stock_aeb_fcw'
  if not sample.engaged:
    return 'disengaged'
  if sample.solver_fault:
    return 'injected_solver_fault'
  return None
