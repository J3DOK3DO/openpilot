"""Synthetic isolation tests only; no assertion here claims native execution."""
import copy
import hashlib
import json
import subprocess
import sys
import tempfile
import types
import unittest
from pathlib import Path
from types import SimpleNamespace as NS
from unittest.mock import patch

import numpy as np

from openpilot.starpilot.longitudinal.c20_shadow import Shadow, admit
from openpilot.starpilot.longitudinal.c20_shadow_smoke import run_synthetic_smoke
from tools.c20_accord11g_long_shadow.r25_gate import command_path_audit, evaluate
from tools.c20_accord11g_long_shadow import r25_gate
from tools.c20_accord11g_long_shadow.r25_model_assets import BUNDLED, MODEL_COMPONENTS, verify_models, verify_one
from tools.c20_accord11g_long_shadow.r25_package import candidate
from tools.c20_accord11g_long_shadow import r25_package as package
from tools.c20_accord11g_long_shadow.python_mpc import verify_receipt


NOW = 1_000_000_000
FLOOR = 800_000_000
SERVICES = ('carState', 'radarState', 'modelV2', 'controlsState', 'deviceState')


def frame():
  lead = NS(present=True, dRel=35.0, vLead=17.0, aLeadK=0.0, aLeadTau=1.5, modelProb=0.8, radar=True)
  absent = NS(present=False)
  data = {
    'carParams': NS(carFingerprint='ACCORD_11G', openpilotLongitudinalControl=False),
    'carState': NS(canValid=True, canTimeout=False, accFaulted=False, cruiseState=NS(enabled=True),
                   gasPressed=False, brakePressed=False, stockAeb=False, stockFcw=False, vEgo=20.0, aEgo=0.0),
    'radarState': NS(mdMonoTime=950_000_000, leadOne=lead, leadTwo=absent,
                     radarErrors=NS(to_dict=lambda: {})),
    'modelV2': NS(velocity=NS(x=[20.0])),
    'controlsState': NS(forceDecel=False),
    'deviceState': NS(started=True, startedMonoTime=700_000_000),
  }
  names = (*SERVICES, 'carParams')
  class SM:
    valid = dict.fromkeys(names, True)
    alive = dict.fromkeys(names, True)
    logMonoTime = dict.fromkeys(names, 950_000_000)
    recv_time = dict.fromkeys(names, .975)
    def __getitem__(self, key):
      return data[key]
  return SM(), data


class SyntheticSolver:
  def __init__(self, status=0):
    self.status = status
  def solve(self):
    return self.status


class SyntheticMpc:
  next_status = 0
  def __init__(self):
    self.solver = SyntheticSolver(self.next_status)
    self.x_sol = np.zeros((13, 3))
    self.v_solution = np.zeros(13)
    self.a_solution = np.zeros(13)
    self.j_solution = np.zeros(12)
  def set_cur_state(self, v, a):
    self.v_solution[0] = v
  def update(self, radar):
    self.solver.solve()
    self.a_solution[1] = -0.125


class R25SyntheticIsolation(unittest.TestCase):
  def test_admitted_snapshot_and_no_input_leak(self):
    sm, data = frame()
    snapshot = admit(sm, NOW, FLOOR, 'ACCORD_11G')
    self.assertIsNotNone(snapshot)
    data['radarState'].leadOne.dRel = 2.0
    self.assertEqual(snapshot.radar.leadOne.dRel, 35.0)

  def test_missing_stale_and_racing_inputs(self):
    for mutate in (
      lambda sm, d: sm.valid.__setitem__('modelV2', False),
      lambda sm, d: sm.logMonoTime.__setitem__('radarState', 700_000_000),
      lambda sm, d: sm.recv_time.__setitem__('carState', .90),
      lambda sm, d: setattr(d['radarState'], 'mdMonoTime', 949_000_000),
      lambda sm, d: setattr(d['carParams'], 'carFingerprint', 'OTHER'),
      lambda sm, d: setattr(d['carParams'], 'openpilotLongitudinalControl', True),
    ):
      with self.subTest(mutate=mutate):
        sm, data = frame()
        mutate(sm, data)
        self.assertIsNone(admit(sm, NOW, FLOOR, 'ACCORD_11G'))

  def test_slow_device_state_freshness_is_not_fast_stream_skew(self):
    # deviceState publishes at 2 Hz; its last frame can be much older than
    # the 20 Hz model/radar frames while remaining a valid diagnostic input.
    now_ns, floor_ns, fast_ns = 3_000_000_000, 1_000_000_000, 2_960_000_000
    sm, data = frame()
    data['deviceState'].startedMonoTime = 500_000_000
    for name in ('carState', 'radarState', 'modelV2', 'controlsState'):
      sm.logMonoTime[name] = fast_ns
      sm.recv_time[name] = 2.98
    data['radarState'].mdMonoTime = fast_ns
    sm.logMonoTime['deviceState'] = 2_100_000_000
    sm.recv_time['deviceState'] = 2.12
    self.assertIsNotNone(admit(sm, now_ns, floor_ns, 'ACCORD_11G'))
    sm.logMonoTime['deviceState'] = 1_500_000_000
    sm.recv_time['deviceState'] = 1.52
    self.assertIsNone(admit(sm, now_ns, floor_ns, 'ACCORD_11G'))
    sm.logMonoTime['deviceState'] = 2_100_000_000
    sm.recv_time['deviceState'] = 2.12
    sm.logMonoTime['controlsState'] = fast_ns - 100_000_000
    self.assertIsNone(admit(sm, now_ns, floor_ns, 'ACCORD_11G'))

  def test_driver_aeb_bad_clock_lead_loss_and_restart(self):
    for field in ('gasPressed', 'brakePressed', 'stockAeb', 'stockFcw', 'accFaulted'):
      sm, data = frame()
      setattr(data['carState'], field, True)
      self.assertIsNone(admit(sm, NOW, FLOOR, 'ACCORD_11G'))
    sm, data = frame()
    data['radarState'].leadOne.present = False
    self.assertIsNone(admit(sm, NOW, FLOOR, 'ACCORD_11G'))
    sm, data = frame()
    data['carState'].cruiseState.enabled = False
    self.assertIsNone(admit(sm, NOW, FLOOR, 'ACCORD_11G'))
    sm, data = frame()
    data['radarState'].radarErrors = NS(to_dict=lambda: {'fault': True})
    self.assertIsNone(admit(sm, NOW, FLOOR, 'ACCORD_11G'))
    sm, data = frame()
    self.assertIsNone(admit(sm, NOW, NOW + 1, 'ACCORD_11G'))
    self.assertIsNone(admit(sm, NOW - 100_000_000, FLOOR, 'ACCORD_11G'))

  def test_synthetic_solver_isolation_and_status(self):
    name = 'openpilot.selfdrive.controls.lib.longitudinal_mpc_lib.long_mpc'
    fake = types.ModuleType(name)
    fake.LongitudinalMpc = SyntheticMpc
    with patch.dict(sys.modules, {name: fake}):
      sm, _ = frame()
      shadow = Shadow('ACCORD_11G', FLOOR)
      first = shadow.step(sm, NOW)
      self.assertEqual(first['execution'], 'PRODUCT_NATIVE_MPC_ONLY')
      self.assertEqual(set(first), {'status', 'execution', 'cycle', 'first_accel_mps2'})
      sm.valid['radarState'] = False
      self.assertEqual(shadow.step(sm, NOW)['execution'], 'NONE')
      self.assertIsNone(shadow.mpc)
      sm, _ = frame()
      SyntheticMpc.next_status = 7
      try:
        self.assertEqual(shadow.step(sm, NOW)['status'], 'NATIVE_UNAVAILABLE_OR_FAILED')
        self.assertIsNone(shadow.mpc)
      finally:
        SyntheticMpc.next_status = 0

  def test_bounded_synthetic_native_smoke_never_uses_vehicle(self):
    name = 'openpilot.selfdrive.controls.lib.longitudinal_mpc_lib.long_mpc'
    fake = types.ModuleType(name)
    fake.LongitudinalMpc = SyntheticMpc
    with patch.dict(sys.modules, {name: fake}):
      result = run_synthetic_smoke(2)
      self.assertEqual(result['classification'], 'SYNTHETIC_LOCAL_NATIVE_MPC_ONLY')
      self.assertEqual(result['status'], 'LOCAL_NUMERICAL_EXECUTION')
      self.assertEqual(result['solve_calls'], 2)
      self.assertEqual(result['native_solve_statuses'], [0, 0])
      self.assertEqual(result['actuation'], 'NONE')
      self.assertEqual(result['vehicle_evidence'], 'NONE')
      SyntheticMpc.next_status = 7
      try:
        self.assertEqual(run_synthetic_smoke(2)['status'], 'NATIVE_UNAVAILABLE_OR_FAILED')
      finally:
        SyntheticMpc.next_status = 0
    with self.assertRaises(ValueError):
      run_synthetic_smoke(0)
    with self.assertRaises(ValueError):
      run_synthetic_smoke(5)

  def test_real_chunked_model_integrity_and_synthetic_tamper(self):
    # Existing published compiled models are verified on disk; this is NOT a
    # QCOM inference test or evidence of a current build.
    repo = Path(__file__).resolve().parents[3]
    self.assertEqual(len(MODEL_COMPONENTS), 7)
    self.assertEqual(BUNDLED[1][2], "7f7198c63d2d9b0d015cc860fdd836db50a4b9a75ab5d56cffd4d4eee5eb7b97")
    self.assertEqual(BUNDLED[1][3], 20768359)
    self.assertEqual(verify_models(repo), [])
    import tempfile
    with tempfile.TemporaryDirectory() as temporary:
      sample = Path(temporary) / 'openpilot/selfdrive/modeld/models'
      sample.mkdir(parents=True)
      data = b'offline fake model fixture'
      digest = hashlib.sha256(data).hexdigest()
      name = 'fixture.pkl'
      (sample / f'{name}.chunkmanifest').write_text('1')
      (sample / f'{name}.chunksha256').write_text(json.dumps({
        'bytes': len(data), 'sha256': digest,
        'parts': [{'bytes': len(data), 'sha256': digest}],
      }))
      part = sample / f'{name}.chunk01of01'
      part.write_bytes(data)
      self.assertEqual(verify_one(Path(temporary), name, 1, digest, len(data)), [])
      part.write_bytes(b'X' + data[1:])
      self.assertTrue(verify_one(Path(temporary), name, 1, digest, len(data)))
      part.unlink()
      self.assertTrue(verify_one(Path(temporary), name, 1, digest, len(data)))

  def test_static_command_path_and_package_block(self):
    repo = Path(__file__).resolve().parents[3]
    self.assertEqual(command_path_audit(repo / 'openpilot/starpilot/longitudinal/c20_shadow.py'), [])
    self.assertEqual(command_path_audit(repo / 'openpilot/starpilot/longitudinal/c20_shadow_smoke.py'), [])
    self.assertEqual(candidate(repo)['status'], 'BLOCKED')

  def test_static_command_path_rejects_publication(self):
    import tempfile
    with tempfile.TemporaryDirectory() as directory:
      path = Path(directory) / 'bad.py'
      path.write_text('from openpilot.cereal.messaging import PubMaster\npub.send("carControl", None)\n')
      findings = command_path_audit(path)
      self.assertIn('forbidden name PubMaster', findings)
      self.assertIn('forbidden attribute send', findings)

  def test_static_command_path_rejects_dynamic_imports(self):
    import tempfile
    with tempfile.TemporaryDirectory() as directory:
      path = Path(directory) / 'bad_dynamic.py'
      path.write_text('import importlib\n'
                      'def deep_import():\n'
                      '  return importlib.import_module("openpilot.selfdrive.car")\n'
                      '__import__("panda")\n'
                      'eval("42")\n')
      findings = command_path_audit(path)
      self.assertIn('forbidden dynamic call import_module', findings)
      self.assertIn('forbidden dynamic call __import__', findings)
      self.assertIn('forbidden dynamic call eval', findings)

  def test_gate_preserves_first_porcelain_filename(self):
    repo = Path(__file__).resolve().parents[3]
    gate = evaluate(repo)
    self.assertEqual(gate['source_audit'], 'PASS')
    self.assertFalse(any('out-of-scope changed paths' in reason for reason in gate['reasons']))
    self.assertEqual(gate['PATH_B2_ACTIVE_LONGITUDINAL'], 'NO_GO')
    self.assertFalse(gate['installable'])

  def test_c21_suffix_only_untrusted_artifacts_are_denied(self):
    from tools.c20_accord11g_long_shadow.r25_package import _build_artifact
    import tempfile
    with tempfile.TemporaryDirectory() as directory:
      repo = Path(directory)
      for name in ('openpilot/starpilot/unsafe.so', 'openpilot/starpilot/unsafe.pkl',
                   'openpilot/system/manager/unsafe.so', 'openpilot/selfdrive/car/honda/unsafe.so'):
        full = repo / name
        full.parent.mkdir(parents=True, exist_ok=True)
        full.write_bytes(b'NON_ELF_UNBUILT_UNTRUSTED_FILE')
        self.assertFalse(r25_gate._artifact_path(repo, name), name)
        self.assertFalse(_build_artifact(repo, name), name)
      # An actual build candidate requires this explicit path plus independent
      # compiler/source hashes and receipt; filename permission alone is not PASS.
      self.assertTrue(r25_gate._artifact_path(repo, 'openpilot/common/libparams_c.so'))

  def test_c21_scope_rejects_unlisted_manager_change(self):
    repo = Path(__file__).resolve().parents[3]
    real_git = r25_gate._git
    def unlisted_change(root, *args):
      if args == ('status', '--porcelain', '--untracked-files=all'):
        return '?? openpilot/system/manager/process_config.py'
      return real_git(root, *args)
    with patch.object(r25_gate, '_git', side_effect=unlisted_change):
      gate = evaluate(repo)
    self.assertTrue(any('out-of-scope changed paths: openpilot/system/manager/process_config.py' in reason
                        for reason in gate['reasons']))
    self.assertFalse(gate['installable'])

  def test_r19_genuine_x86_receipt_remains_historical(self):
    self.assertEqual(verify_receipt(expected_sha256='bf69aedd22f4f143e6c6997e3ab64e84870f36315802c4321bdd6f2aadd0c561')['status'],
                     'VERIFIED_LOCAL_EXECUTION_RECEIPT')


def git(repo, *args):
  return subprocess.check_output(['git', '-C', str(repo), *args], text=True).strip()


class PackageReceiptLineage(unittest.TestCase):
  def setUp(self):
    self.temporary = tempfile.TemporaryDirectory()
    self.addCleanup(self.temporary.cleanup)
    self.repo = Path(self.temporary.name) / 'repo'
    self.repo.mkdir()
    git(self.repo, 'init', '-q')
    git(self.repo, 'config', 'user.name', 'Receipt Test')
    git(self.repo, 'config', 'user.email', 'receipt@example.invalid')
    self.artifacts = {}
    (self.repo / 'baseline.txt').write_text('trusted testing base\n')
    for name in (str(p) for p in (*package.REQUIRED_ARM, *package.REQUIRED_MODELS)):
      self.add_artifact(name)
    # A real catalog entry that exists but was unchanged by this build must
    # not be smuggled into the receipt as an extra.
    self.unchanged_extra = 'openpilot/selfdrive/pandad/pandad'
    self.add_artifact(self.unchanged_extra)
    del self.artifacts[self.unchanged_extra]
    self.commit('baseline')
    self.start = git(self.repo, 'rev-parse', 'HEAD')
    (self.repo / 'source.txt').write_text('source change\n')
    self.commit('source')
    self.source = git(self.repo, 'rev-parse', 'HEAD')
    self.add_artifact('openpilot/common/libparams_c.so')
    (self.repo / 'prebuilt').touch()
    (self.repo / 'prebuilt.json').write_text('{"fixture": true}\n')
    self.commit('product')
    self.product = git(self.repo, 'rev-parse', 'HEAD')
    self.receipt = {
      'schema_version': 1, 'source_revision': self.source, 'revision': self.product,
      'build_system': 'scons', 'build_exit': 0, 'architecture': 'aarch64',
      'artifacts_sha256': self.artifacts,
    }
    # Only the unrelated source, model and architecture gates are simulated.
    # candidate() and every Git lineage, inventory and digest check run as written.
    self.gate = {'git': 'CLEAN', 'head': self.product, 'source_audit': 'PASS',
                 'reasons': [], 'exact_prebuilt_receipt': True}
    self.patchers = [patch.object(package, 'START', self.start),
                     patch.object(package, 'evaluate', return_value=self.gate),
                     patch.object(package, 'verify_models', return_value=[])]
    for patcher in self.patchers:
      patcher.start()
      self.addCleanup(patcher.stop)

  def commit(self, message):
    git(self.repo, 'add', '-A')
    git(self.repo, 'commit', '-q', '-m', message)

  def add_artifact(self, name):
    path = self.repo / name
    path.parent.mkdir(parents=True, exist_ok=True)
    data = (b'\x7fELF' + b'\x02\x01' + bytes(12) + b'\xb7\x00' + name.encode()) if name in {str(p) for p in package.REQUIRED_ARM} else name.encode()
    path.write_bytes(data)
    self.artifacts[name] = hashlib.sha256(data).hexdigest()

  def result(self, receipt):
    path = Path(self.temporary.name) / 'receipt.json'
    path.write_text(json.dumps(receipt))
    return package.candidate(self.repo, path)

  def assert_blocked(self, receipt):
    result = self.result(receipt)
    self.assertEqual(result['status'], 'BLOCKED', result)
    self.assertTrue(any('receipt' in reason for reason in result['reasons']), result)

  def test_complete_direct_parent_receipt_passes(self):
    self.assertEqual(self.result(self.receipt)['status'], 'PACKAGE_ELIGIBLE_UNVERIFIED_DEVICE')

  def test_product_self_source_and_required_only_receipt_rejected(self):
    forged = copy.deepcopy(self.receipt)
    forged['source_revision'] = self.product
    forged['artifacts_sha256'] = {name: forged['artifacts_sha256'][name]
                                   for name in map(str, (*package.REQUIRED_ARM, *package.REQUIRED_MODELS))}
    self.assert_blocked(forged)

  def test_omitted_generated_output_and_extra_unchanged_output_rejected(self):
    omitted = copy.deepcopy(self.receipt)
    del omitted['artifacts_sha256']['openpilot/common/libparams_c.so']
    self.assert_blocked(omitted)
    omitted_required = copy.deepcopy(self.receipt)
    del omitted_required['artifacts_sha256'][str(package.REQUIRED_ARM[0])]
    self.assert_blocked(omitted_required)
    extra = copy.deepcopy(self.receipt)
    name = self.unchanged_extra
    extra['artifacts_sha256'][name] = hashlib.sha256(name.encode()).hexdigest()
    self.assert_blocked(extra)

  def test_non_parent_ancestor_and_unrelated_commit_rejected(self):
    ancestor = copy.deepcopy(self.receipt)
    ancestor['source_revision'] = self.start
    self.assert_blocked(ancestor)
    git(self.repo, 'checkout', '-q', '-b', 'unrelated', self.start)
    (self.repo / 'other_source.txt').write_text('other\n')
    self.commit('unrelated source')
    sibling = git(self.repo, 'rev-parse', 'HEAD')
    git(self.repo, 'checkout', '-q', self.product)
    unrelated = copy.deepcopy(self.receipt)
    unrelated['source_revision'] = sibling
    self.assert_blocked(unrelated)

  def test_unauthorized_path_bad_hash_and_malformed_inputs_rejected(self):
    for value in ('0' * 64, 42, None):
      receipt = copy.deepcopy(self.receipt)
      receipt['artifacts_sha256']['openpilot/common/libparams_c.so'] = value
      self.assert_blocked(receipt)
    for name in ('../escape.so', 'openpilot/system/manager/unsafe.so', 'prebuilt.json'):
      receipt = copy.deepcopy(self.receipt)
      receipt['artifacts_sha256'][name] = '0' * 64
      self.assert_blocked(receipt)
    for value in (False, None, 'bad', self.product):
      receipt = copy.deepcopy(self.receipt)
      receipt['source_revision'] = value
      self.assert_blocked(receipt)
    for field, value in (('schema_version', True), ('build_exit', False),
                         ('artifacts_sha256', [])):
      receipt = copy.deepcopy(self.receipt)
      receipt[field] = value
      self.assert_blocked(receipt)

  def test_product_source_change_and_symlink_artifact_rejected(self):
    git(self.repo, 'reset', '--soft', self.source)
    (self.repo / 'source.txt').write_text('modified after build\n')
    self.commit('product with source change')
    changed_source = copy.deepcopy(self.receipt)
    changed_source['revision'] = self.gate['head'] = git(self.repo, 'rev-parse', 'HEAD')
    self.assert_blocked(changed_source)

    git(self.repo, 'reset', '--soft', self.source)
    (self.repo / 'source.txt').write_text('source change\n')
    artifact = self.repo / 'openpilot/common/libparams_c.so'
    data = artifact.read_bytes()
    artifact.unlink()
    outside = Path(self.temporary.name) / 'outside.so'
    outside.write_bytes(data)
    artifact.symlink_to(outside)
    self.commit('product with symlink')
    symlink = copy.deepcopy(self.receipt)
    symlink['revision'] = self.gate['head'] = git(self.repo, 'rev-parse', 'HEAD')
    self.assert_blocked(symlink)

  def test_source_commit_with_generated_output_and_duplicate_json_key_rejected(self):
    path = Path(self.temporary.name) / 'receipt.json'
    path.write_text(json.dumps(self.receipt).replace('"schema_version": 1,', '"schema_version": 1, "schema_version": 1,', 1))
    self.assertEqual(package.candidate(self.repo, path)['status'], 'BLOCKED')

    git(self.repo, 'checkout', '-q', '-b', 'tainted_source', self.start)
    (self.repo / 'source.txt').write_text('source change\n')
    (self.repo / self.unchanged_extra).write_bytes(b'changed generated output')
    self.commit('source plus generated output')
    source = git(self.repo, 'rev-parse', 'HEAD')
    self.add_artifact('openpilot/common/libparams_c.so')
    (self.repo / 'prebuilt').touch()
    (self.repo / 'prebuilt.json').write_text('{"fixture": true}\n')
    self.commit('product after tainted source')
    tainted = copy.deepcopy(self.receipt)
    tainted['source_revision'] = source
    tainted['revision'] = self.gate['head'] = git(self.repo, 'rev-parse', 'HEAD')
    self.assert_blocked(tainted)


if __name__ == '__main__':
  unittest.main()
