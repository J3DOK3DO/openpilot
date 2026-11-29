"""Manual, bounded offline replay projection for non-actuating C22 calculations."""
from __future__ import annotations

import argparse
import json
import math
import os
from pathlib import Path
import stat
import tempfile

ROOT = Path(__file__).resolve().parents[3]
EVIDENCE = Path('/home/jdkd/C22_RCM_E_M_EVIDENCE_20261129')
SCHEMA = 'c22.rcm.snapshot.v1'
SOURCE = 'sanitized_offline_capture'
UNITS = {'time': 'monotonic_ns', 'speed': 'm/s', 'acceleration': 'm/s^2',
         'distance': 'm', 'angle': 'rad', 'steering': 'deg', 'cruise': 'km/h'}
MAX_BYTES = 2_000_000
MAX_CYCLES = 256


def _exact(value, fields: set[str], where: str) -> dict:
  if type(value) is not dict or set(value) != fields:
    raise ValueError(f'{where}: expected exact fields {sorted(fields)}')
  return value


def _number(value, where: str, minimum: float, maximum: float) -> float:
  if type(value) not in (int, float) or not math.isfinite(value) or not minimum <= value <= maximum:
    raise ValueError(f'{where}: invalid bounded finite number')
  return float(value)


def _boolean(value, where: str) -> bool:
  if type(value) is not bool:
    raise ValueError(f'{where}: expected boolean')
  return value


def _pairs(items):
  result = {}
  for key, value in items:
    if key in result:
      raise ValueError(f'duplicate JSON field: {key}')
    result[key] = value
  return result


def _invalid_constant(value):
  raise ValueError(f'invalid JSON constant: {value}')


def _device_guard() -> None:
  if Path('/data/openpilot').exists() or '/data/openpilot' in str(ROOT) or Path('/data/params').exists():
    raise RuntimeError('refuse Comma device or /data/openpilot')


def _service(services: dict, name: str, fields: set[str]):
  envelope = _exact(services[name], {'timestamp_ns', 'valid', 'alive', 'payload'}, name)
  stamp = envelope['timestamp_ns']
  if type(stamp) is not int or stamp <= 0:
    raise ValueError(f'{name}: invalid timestamp_ns')
  valid = _boolean(envelope['valid'], f'{name}.valid')
  alive = _boolean(envelope['alive'], f'{name}.alive')
  return stamp, valid and alive, _exact(envelope['payload'], fields, f'{name}.payload')


def _sample(record: dict):
  from tools.c22_accord11g_full_long_sil.contract import SERVICES, Sample, admit

  _exact(record, {'schema', 'source', 'capture_id', 'snapshot_ns', 'units', 'safety', 'services'}, 'snapshot')
  if record['schema'] != SCHEMA or record['source'] != SOURCE or record['units'] != UNITS:
    raise ValueError('unsupported schema, source, or units')
  capture_id = record['capture_id']
  if type(capture_id) is not str or not 1 <= len(capture_id) <= 64 or not capture_id.isascii() or not all(c.isalnum() or c in '_-' for c in capture_id):
    raise ValueError('invalid capture_id')
  tick = record['snapshot_ns']
  if type(tick) is not int or tick <= 0:
    raise ValueError('invalid snapshot_ns')
  safety = _exact(record['safety'], {'stockAeb', 'stockFcw'}, 'safety')
  aeb = _boolean(safety['stockAeb'], 'safety.stockAeb')
  fcw = _boolean(safety['stockFcw'], 'safety.stockFcw')
  services = _exact(record['services'], set(SERVICES), 'services')
  stamps = {}
  invalid = None
  definitions = {
    'carState': {'vEgo_mps', 'aEgo_mps2', 'vCruise_kph', 'canValid', 'canTimeout', 'brakePressed', 'gasPressed', 'steeringAngleDeg'},
    'radarState': {'leadOne'},
    'modelV2': {'shouldStop', 'stopDistance_m'},
    'controlsState': {'longControlState', 'forceDecel'},
    'selfdriveState': {'enabled'},
    'carControl': {'enabled', 'longActive', 'pitch_rad'},
    'vehicleParameters': {'roll_rad', 'angleOffsetDeg'},
  }
  payloads = {}
  for name in SERVICES:
    stamps[name], healthy, payloads[name] = _service(services, name, definitions[name])
    if not healthy and invalid is None:
      invalid = name
  cs, radar, model = payloads['carState'], payloads['radarState'], payloads['modelV2']
  ctl, sd, cc, vp = (payloads[name] for name in ('controlsState', 'selfdriveState', 'carControl', 'vehicleParameters'))
  lead = _exact(radar['leadOne'], {'present', 'dRel_m', 'vLead_mps'}, 'radarState.leadOne')
  present = _boolean(lead['present'], 'leadOne.present')
  gap = _number(lead['dRel_m'], 'leadOne.dRel_m', 0.001, 500) if present else None
  if not present and lead['dRel_m'] is not None:
    raise ValueError('absent lead requires null dRel_m')
  stop = model['stopDistance_m']
  if stop is not None:
    stop = _number(stop, 'model.stopDistance_m', 0, 500)
  if ctl['longControlState'] != 'pid':
    raise ValueError('unsupported longControlState')
  sd_enabled = _boolean(sd['enabled'], 'selfdriveState.enabled')
  cc_enabled = _boolean(cc['enabled'], 'carControl.enabled')
  long_active = _boolean(cc['longActive'], 'carControl.longActive')
  force_decel = _boolean(ctl['forceDecel'], 'controlsState.forceDecel')
  sample = Sample(
    name=capture_id, tick_ns=tick, stamps=stamps,
    speed_mps=_number(cs['vEgo_mps'], 'carState.vEgo_mps', 0, 70),
    accel_mps2=_number(cs['aEgo_mps2'], 'carState.aEgo_mps2', -10, 10),
    cruise_kph=_number(cs['vCruise_kph'], 'carState.vCruise_kph', 0.001, 160),
    can_valid=_boolean(cs['canValid'], 'carState.canValid'),
    can_timeout=_boolean(cs['canTimeout'], 'carState.canTimeout'),
    brake=_boolean(cs['brakePressed'], 'carState.brakePressed'),
    gas=_boolean(cs['gasPressed'], 'carState.gasPressed'),
    steering_angle_deg=_number(cs['steeringAngleDeg'], 'carState.steeringAngleDeg', -720, 720),
    lead_m=gap, lead_speed_mps=_number(lead['vLead_mps'], 'leadOne.vLead_mps', 0, 70),
    model_stop=_boolean(model['shouldStop'], 'model.shouldStop'), stop_distance_m=stop,
    engaged=sd_enabled and cc_enabled and long_active and not force_decel,
    pitch_rad=_number(cc['pitch_rad'], 'carControl.pitch_rad', -.3, .3),
    roll_rad=_number(vp['roll_rad'], 'vehicleParameters.roll_rad', -.3, .3),
    angle_offset_deg=_number(vp['angleOffsetDeg'], 'vehicleParameters.angleOffsetDeg', -20, 20),
    aeb=aeb, fcw=fcw, invalid_service=invalid)
  reason = admit(sample, None)
  structural = {'invalid_name', 'invalid_tick', 'missing_service', 'invalid_service_name',
                'incoherent_stamps', 'nonfinite_input', 'out_of_range', 'invalid_lead',
                'invalid_stop_distance', 'invalid_flag'}
  if reason in structural:
    raise ValueError(f'invalid snapshot data: {reason}')
  return sample


def load_replay(path: Path):
  _device_guard()
  if not path.is_absolute() or path.suffix not in ('.json', '.jsonl') or path.resolve().is_relative_to('/data'):
    raise ValueError('replay requires an absolute local .json or .jsonl path outside /data')
  fd = os.open(path, os.O_RDONLY | os.O_NOFOLLOW)
  try:
    info = os.fstat(fd)
    if not stat.S_ISREG(info.st_mode) or not 0 < info.st_size <= MAX_BYTES:
      raise ValueError('replay file is not a bounded regular file')
    with os.fdopen(fd, 'r', encoding='utf-8') as stream:
      fd = -1
      raw = stream.read(MAX_BYTES + 1)
  finally:
    if fd >= 0:
      os.close(fd)
  if len(raw.encode('utf-8')) > MAX_BYTES:
    raise ValueError('replay file exceeds byte limit')
  decoder = lambda value: json.loads(value, object_pairs_hook=_pairs, parse_constant=_invalid_constant)
  records = decoder(raw) if path.suffix == '.json' else [decoder(line) for line in raw.splitlines() if line.strip()]
  if type(records) is dict:
    records = [records]
  if type(records) is not list or not 0 < len(records) <= MAX_CYCLES:
    raise ValueError('replay cycle count outside bounds')
  samples = tuple(_sample(record) for record in records)
  if len({sample.name for sample in samples}) != 1:
    raise ValueError('capture_id changes within replay')
  if any(b.tick_ns <= a.tick_ns for a, b in zip(samples, samples[1:])):
    raise ValueError('snapshot times must increase strictly')
  return samples


def evaluate(*, replay: Path | None = None, synthetic: str | None = None, native: bool = False) -> dict:
  _device_guard()
  from tools.c22_accord11g_full_long_sil.source_gate import check
  check(ROOT)
  from tools.c22_accord11g_full_long_sil.runner import run
  from tools.c22_accord11g_full_long_sil.scenarios import cases
  if (replay is None) == (synthetic is None):
    raise ValueError('exactly one offline input mode is required')
  if replay is not None:
    samples = load_replay(replay)
    label = SOURCE
  else:
    if synthetic not in cases():
      raise ValueError('unknown synthetic scenario')
    samples = cases()[synthetic]
    label = 'synthetic_fixture'
  with tempfile.TemporaryDirectory(prefix='c22_rcm_params_', dir='/tmp') as params_root:
    before = os.environ.get('PARAMS_ROOT')
    os.environ['PARAMS_ROOT'] = params_root
    try:
      result = run(samples, native=native)
    finally:
      if before is None:
        os.environ.pop('PARAMS_ROOT', None)
      else:
        os.environ['PARAMS_ROOT'] = before
  for row in result['cycles']:
    row.pop('solve_seconds', None)
  result.update(schema=SCHEMA, input_source=label,
                frozen_c21_sha='a567ef0fd00a66486ade4d555ccd1486ec9d01b3',
                frozen_c22_sha='bba7fb77f254ec9814e2ec8a3f0c2cff074b096c',
                qualification='OFFLINE_ONLY_NO_GO_ACTIVE_LONGITUDINAL')
  return result


def write_evidence(path: Path, result: dict) -> None:
  _device_guard()
  if not path.is_absolute() or path.parent != EVIDENCE or path.suffix != '.json' or path.name.startswith('.'):
    raise ValueError(f'output must be a new .json file directly in {EVIDENCE}')
  if not EVIDENCE.is_dir() or EVIDENCE.is_symlink():
    raise ValueError('evidence directory unavailable or symlinked')
  data = (json.dumps(result, sort_keys=True, indent=2, allow_nan=False) + '\n').encode()
  fd = os.open(path, os.O_WRONLY | os.O_CREAT | os.O_EXCL | os.O_NOFOLLOW, 0o600)
  with os.fdopen(fd, 'wb') as stream:
    stream.write(data)


def main() -> None:
  parser = argparse.ArgumentParser(description='C22 manual non-actuating offline evaluator')
  mode = parser.add_mutually_exclusive_group(required=True)
  mode.add_argument('--offline-replay', type=Path)
  mode.add_argument('--synthetic')
  parser.add_argument('--native', action='store_true')
  parser.add_argument('--output', type=Path, required=True)
  args = parser.parse_args()
  try:
    result = evaluate(replay=args.offline_replay, synthetic=args.synthetic, native=args.native)
    write_evidence(args.output, result)
  except (OSError, ValueError, RuntimeError) as exc:
    parser.exit(2, f'HOLD: {exc}\n')


if __name__ == '__main__':
  main()
