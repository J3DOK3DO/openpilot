import ast
from dataclasses import replace
from pathlib import Path
import unittest
import tempfile

from tools.c22_accord11g_full_long_sil.contract import SERVICES, admit
from tools.c22_accord11g_full_long_sil.runner import ROOT, run
from tools.c22_accord11g_full_long_sil.scenarios import cases, frame
from tools.c22_accord11g_full_long_sil.source_gate import (PACKAGE, ORIGINAL_FILES, REVIEWED_FILES, PRODUCT_FILES, admit_changed_paths,
                                                         check, check_launcher, check_python, check_physical_inventory)


class OfflineContractTests(unittest.TestCase):
  def test_source_scope_and_forbidden_calls(self):
    check(ROOT)
    package = Path(__file__).parent
    forbidden = {'PubMaster', 'SubMaster', 'Params', 'Panda', 'CANPacker', 'CarController'}
    for path in package.glob('*.py'):
      tree = ast.parse(path.read_text())
      called = {node.func.id for node in ast.walk(tree)
                if isinstance(node, ast.Call) and isinstance(node.func, ast.Name)}
      self.assertFalse(called & forbidden, (path, called & forbidden))

  def test_every_synthetic_scenario_is_bounded_and_labeled(self):
    for name, samples in cases().items():
      with self.subTest(name=name):
        output = run(samples, native=False)
        self.assertEqual(len(output['cycles']), len(samples))
        self.assertTrue(all(row['label'] == 'HYPOTHETICAL/NON_ACTUATING' for row in output['cycles']))
        self.assertTrue(all(row['hypothetical_accel_mps2'] is None for row in output['cycles']))
        self.assertTrue(all(row['solver_status'] is None for row in output['cycles']))

  def test_missing_stale_nonfinite_and_override_veto(self):
    good = frame('good', 2)
    self.assertIsNone(admit(good, None))
    self.assertEqual(admit(replace(good, stamps={name: good.tick_ns for name in SERVICES if name != 'modelV2'}), None),
                     'missing_service')
    self.assertEqual(admit(replace(good, stamps={**good.stamps, 'modelV2': good.tick_ns - 200_000_000}), None),
                     'stale_modelV2')
    self.assertEqual(admit(replace(good, speed_mps=float('nan')), None), 'nonfinite_input')
    self.assertEqual(admit(replace(good, brake=1), None), 'invalid_flag')
    self.assertEqual(admit(replace(good, tick_ns=good.tick_ns + 50_000_000), good.tick_ns, good.stamps),
                     'repeated_modelV2')
    for changes, reason in (({'gas': True}, 'driver_override'), ({'brake': True}, 'driver_override'),
                            ({'aeb': True}, 'stock_aeb_fcw'), ({'fcw': True}, 'stock_aeb_fcw'),
                            ({'can_valid': False}, 'can_fault'), ({'engaged': False}, 'disengaged'),
                            ({'solver_fault': True}, 'injected_solver_fault')):
      self.assertEqual(admit(replace(good, **changes), None), reason)

  def test_recovery_needs_new_fresh_sample_and_never_reuses_accel(self):
    samples = (frame('recovery', 1), frame('recovery', 2, brake=True),
               frame('recovery', 3), frame('recovery', 4))
    rows = run(samples, native=False)['cycles']
    self.assertEqual([row['status'] for row in rows],
                     ['HOST_CONTRACT_ONLY', 'VETO', 'VETO', 'HOST_CONTRACT_ONLY'])
    self.assertEqual(rows[2]['reason'], 'recovery_confirmation')
    self.assertTrue(all(row['hypothetical_accel_mps2'] is None for row in rows))

  def test_duplicate_tick_and_max_cycles(self):
    sample = frame('repeat', 1)
    self.assertEqual(admit(sample, sample.tick_ns), 'nonmonotonic_tick')
    with self.assertRaises(ValueError):
      run((sample,) * 257, native=False)


  def test_exact_reviewed_file_catalog_rejects_unreviewed_shell_and_missing_files(self):
    admit_changed_paths(REVIEWED_FILES)
    for extra in (PACKAGE + 'unreviewed.sh', PACKAGE + 'stealth_payload.py',
                  'openpilot/system/manager/evil.py'):
      with self.subTest(extra=extra), self.assertRaises(RuntimeError):
        admit_changed_paths(REVIEWED_FILES | {extra})
    with self.assertRaises(RuntimeError):
      admit_changed_paths(REVIEWED_FILES - {PACKAGE + 'runner.py'})

  def test_native_launcher_digest_and_prohibited_calls_fail_closed(self):
    check_launcher(ROOT / PACKAGE / 'run_native_qemu.sh')
    with tempfile.TemporaryDirectory() as directory:
      bad_shell = Path(directory) / 'run_native_qemu.sh'
      bad_shell.write_text('#!/bin/sh\necho unreviewed\n')
      with self.assertRaises(RuntimeError):
        check_launcher(bad_shell)
      bad_python = Path(directory) / 'stealth.py'
      bad_python.write_text('def unsafe():\n  PubMaster([])\n')
      with self.assertRaises(RuntimeError):
        check_python(bad_python)



  def test_physical_inventory_rejects_ignored_extensions_bytecode_and_directories(self):
    with tempfile.TemporaryDirectory() as directory:
      root = Path(directory) / 'offline'
      root.mkdir()
      for name in (Path(path).name for path in ORIGINAL_FILES):
        (root / name).write_text('synthetic test file')
      check_physical_inventory(root)
      for bad in ('runner.so', 'runner.cpython-312-x86_64-linux-gnu.so', 'payload.pyc', 'evil.tmp'):
        p = root / bad
        p.write_bytes(b'UNTRUSTED')
        with self.subTest(bad=bad), self.assertRaises(RuntimeError):
          check_physical_inventory(root)
        p.unlink()
      p = root / '__pycache__'
      p.mkdir()
      with self.assertRaises(RuntimeError):
        check_physical_inventory(root)



  def test_explicit_authenticated_native_artifact_path_admission(self):
    # Path scope is not a substitute for the official build receipt or Panda signing.
    admit_changed_paths(REVIEWED_FILES | PRODUCT_FILES)
    for bad in ('openpilot/starpilot/unsafe.so', 'openpilot/starpilot/unsafe.pkl',
                'panda/board/obj/evil.signed', 'openpilot/selfdrive/car/honda/evil.py'):
      with self.subTest(bad=bad), self.assertRaises(RuntimeError):
        admit_changed_paths(REVIEWED_FILES | PRODUCT_FILES | {bad})
    with self.assertRaises(RuntimeError):
      admit_changed_paths(REVIEWED_FILES | {next(iter(PRODUCT_FILES - {'prebuilt.json', 'prebuilt'}))})


if __name__ == '__main__':
  unittest.main()
