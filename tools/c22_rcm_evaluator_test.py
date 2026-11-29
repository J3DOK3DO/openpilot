"""E-G offline replay admission and native chain qualification."""
import copy
import json
import os
from pathlib import Path
import tempfile
import unittest

from openpilot.starpilot.longitudinal.c22_rcm_evaluator import (SCHEMA, SOURCE,
                                                                UNITS, evaluate, load_replay,
                                                                write_evidence)
from tools.c22_accord11g_full_long_sil.source_gate import (EG_FILES, REVIEWED_FILES,
                                                         admit_changed_paths, check_eg_inventory)

ROOT = Path(__file__).resolve().parents[1]
SERVICES = ('modelV2', 'radarState', 'carState', 'controlsState',
            'selfdriveState', 'carControl', 'vehicleParameters')


def snapshot(index):
  tick = 10_000_000_000 + index * 50_000_000
  payload = {
    'modelV2': {'shouldStop': False, 'stopDistance_m': None},
    'radarState': {'leadOne': {'present': True, 'dRel_m': 55.0, 'vLead_mps': 24.0}},
    'carState': {'vEgo_mps': 25.0, 'aEgo_mps2': 0.0, 'vCruise_kph': 90.0,
                 'canValid': True, 'canTimeout': False, 'brakePressed': False,
                 'gasPressed': False, 'steeringAngleDeg': 0.0},
    'controlsState': {'longControlState': 'pid', 'forceDecel': False},
    'selfdriveState': {'enabled': True},
    'carControl': {'enabled': True, 'longActive': True, 'pitch_rad': 0.0},
    'vehicleParameters': {'roll_rad': 0.0, 'angleOffsetDeg': 0.0},
  }
  return {'schema': SCHEMA, 'source': SOURCE, 'capture_id': 'test_capture',
          'snapshot_ns': tick, 'units': UNITS.copy(),
          'safety': {'stockAeb': False, 'stockFcw': False},
          'services': {name: {'timestamp_ns': tick, 'valid': True, 'alive': True,
                              'payload': payload[name]} for name in SERVICES}}


def replay_file(records, suffix='.jsonl'):
  directory = tempfile.TemporaryDirectory()
  path = Path(directory.name) / ('capture' + suffix)
  path.write_text(('\n'.join(json.dumps(record) for record in records) + '\n') if suffix == '.jsonl'
                  else json.dumps(records))
  return directory, path


class ReplayTests(unittest.TestCase):
  def test_strict_projection_and_fault_recovery(self):
    rows = [snapshot(i) for i in range(1, 9)]
    rows[1]['safety']['stockAeb'] = True
    rows[2]['safety']['stockFcw'] = True
    rows[3]['services']['radarState']['timestamp_ns'] -= 200_000_000
    rows[4]['services']['modelV2']['timestamp_ns'] -= 200_000_000
    rows[5]['services']['carState']['payload']['canValid'] = False
    rows[6]['services']['carState']['payload']['brakePressed'] = True
    rows[7]['services']['selfdriveState']['payload']['enabled'] = False
    directory, path = replay_file(rows)
    with directory:
      output = evaluate(replay=path)
    self.assertEqual(output['input_source'], SOURCE)
    self.assertEqual(output['frozen_c22_sha'], 'bba7fb77f254ec9814e2ec8a3f0c2cff074b096c')
    self.assertEqual([r['reason'] for r in output['cycles'][1:]],
                     ['stock_aeb_fcw', 'stock_aeb_fcw', 'stale_radarState',
                      'stale_modelV2', 'can_fault', 'driver_override', 'disengaged'])
    self.assertTrue(all(r['hypothetical_accel_mps2'] is None for r in output['cycles']))
    fresh = [snapshot(i) for i in range(1, 5)]
    fresh[1]['services']['carState']['payload']['gasPressed'] = True
    directory, path = replay_file(fresh)
    with directory:
      output = evaluate(replay=path)
    self.assertEqual([r['status'] for r in output['cycles']],
                     ['HOST_CONTRACT_ONLY', 'VETO', 'VETO', 'HOST_CONTRACT_ONLY'])
    self.assertEqual(output['cycles'][2]['reason'], 'recovery_confirmation')

  def test_schema_times_validity_and_limits(self):
    good = [snapshot(1), snapshot(2)]
    failures = []
    duplicate = copy.deepcopy(good)
    duplicate[1]['snapshot_ns'] = duplicate[0]['snapshot_ns']
    failures.append(duplicate)
    bad_units = copy.deepcopy(good)
    bad_units[0]['units']['speed'] = 'mph'
    failures.append(bad_units)
    bad_source = copy.deepcopy(good)
    bad_source[0]['source'] = 'live_ipc'
    failures.append(bad_source)
    extra = copy.deepcopy(good)
    extra[0]['services']['carState']['payload']['unknown'] = True
    failures.append(extra)
    nonfinite = copy.deepcopy(good)
    nonfinite[0]['services']['carState']['payload']['vEgo_mps'] = float('nan')
    failures.append(nonfinite)
    for records in failures:
      directory, path = replay_file(records)
      with directory, self.subTest(kind=len(failures)):
        with self.assertRaises(ValueError):
          load_replay(path)
    directory, path = replay_file([snapshot(i) for i in range(1, 258)])
    with directory, self.assertRaises(ValueError):
      load_replay(path)
    record = snapshot(1)
    record['services']['radarState']['valid'] = False
    directory, path = replay_file([record])
    with directory:
      self.assertEqual(evaluate(replay=path)['cycles'][0]['reason'], 'invalid_radarState')
    with tempfile.TemporaryDirectory() as directory:
      path = Path(directory) / 'capture.json'
      path.write_text('{"schema":"a","schema":"b"}')
      with self.assertRaisesRegex(ValueError, 'duplicate JSON field'):
        load_replay(path)

  def test_synthetic_mode_and_evidence_path(self):
    output = evaluate(synthetic='highway_free_flow')
    self.assertEqual(output['input_source'], 'synthetic_fixture')
    self.assertTrue(all(row['solver_status'] is None for row in output['cycles']))
    self.assertTrue(any(row['reason'] == 'injected_solver_fault'
                        for row in evaluate(synthetic='solver_error')['cycles'] if row['status'] == 'VETO'))
    with tempfile.TemporaryDirectory() as directory:
      with self.assertRaises(ValueError):
        write_evidence(Path(directory) / 'outside.json', output)

  def test_exact_admission_and_physical_shadow_rejection(self):
    admit_changed_paths(REVIEWED_FILES)
    for extra in ('tools/c22_rcm_hidden.py', 'tools/c22_rcm_hidden.so',
                  'tools/.c22_rcm_hidden.so',
                  'openpilot/starpilot/longitudinal/c22_rcm_shadow.pyc'):
      with self.subTest(extra=extra), self.assertRaises(RuntimeError):
        admit_changed_paths(REVIEWED_FILES | {extra})
    with self.assertRaises(RuntimeError):
      admit_changed_paths(REVIEWED_FILES - {next(iter(EG_FILES))})
    check_eg_inventory(ROOT)
    with tempfile.TemporaryDirectory() as directory:
      fixture_root = Path(directory)
      for name in EG_FILES:
        path = fixture_root / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text('reviewed placeholder')
      check_eg_inventory(fixture_root)
      path = fixture_root / 'tools/c22_rcm_shadow.so'
      path.write_bytes(b'UNREVIEWED')
      with self.assertRaises(RuntimeError):
        check_eg_inventory(fixture_root)


@unittest.skipUnless(os.getenv('C22_NATIVE_TEST') == '1', 'requires actual ARM64/QEMU native runtime')
class NativeReplayTests(unittest.TestCase):
  def test_recorded_projection_calls_full_native_chain(self):
    records = [snapshot(i) for i in range(1, 5)]
    records[1]['services']['carState']['payload']['brakePressed'] = True
    directory, path = replay_file(records)
    with directory:
      first = evaluate(replay=path, native=True)
      second = evaluate(replay=path, native=True)
      rows = first['cycles']
    self.assertEqual(first, second)
    self.assertTrue(all('solve_seconds' not in row for row in rows))
    self.assertEqual(len(rows), 4)
    self.assertEqual([row['status'] for row in rows],
                     ['NATIVE_CALCULATION', 'VETO', 'VETO', 'NATIVE_CALCULATION'])
    self.assertEqual(rows[1]['reason'], 'driver_override')
    self.assertEqual(rows[2]['reason'], 'recovery_confirmation')
    self.assertTrue(all(row['solver_status'] == 0 and row['hypothetical_accel_mps2'] is not None
                        for row in (rows[0], rows[3])))
    self.assertTrue(all(row['solver_status'] is None and row['hypothetical_accel_mps2'] is None
                        for row in (rows[1], rows[2])))


if __name__ == '__main__':
  unittest.main()
