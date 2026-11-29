"""Deterministic C21 testing-base source/build gate; never authorizes actuation."""
from __future__ import annotations

import argparse
import ast
import json
from pathlib import Path
import subprocess

from .native_preflight import elf_machine, qualify
from .r25_model_assets import MODEL_COMPONENTS

START = '65bf82f608834095e1787c8f3e0c56753ee19235'
C19 = Path('/home/jdkd/accord11g_c19_stable_c82_minimal_release_20261124')
C19_SHA = 'a32dcc0a6e62a4e2a15d9ac4425424e598313c98'
SHADOW = Path('openpilot/starpilot/longitudinal/c20_shadow.py')
SMOKE = Path('openpilot/starpilot/longitudinal/c20_shadow_smoke.py')
# Exact testing-base migration scope. Do not derive this from the live diff.
ALLOWED = {
  'opendbc_repo/opendbc/car/car_helpers.py',
  'opendbc_repo/opendbc/car/honda/accord_mvl_stock.py',
  'opendbc_repo/opendbc/car/honda/discovery.py',
  'opendbc_repo/opendbc/car/honda/tests/test_accord11g_discovery_c18.py',
  'opendbc_repo/opendbc/car/honda/tests/test_accord11g_hybrid_c18.py',
  'opendbc_repo/opendbc/car/honda/tests/test_accord_mvl_interrupt_c18.py',
  'opendbc_repo/opendbc/car/honda/tests/test_accord_mvl_stock.py',
  'opendbc_repo/opendbc/car/honda/tests/testdata/accord11g_startup_discovery.json',
  'opendbc_repo/opendbc/safety/modes/honda_stock_aol.h',
  'opendbc_repo/opendbc/safety/tests/libsafety/safety.c',
  'opendbc_repo/opendbc/safety/tests/test_honda_stock_aol.py',
  'openpilot/starpilot/aol/tests/test_accord11g_c82_lkas_hardening.py',
  'openpilot/starpilot/aol/tests/test_honda_canfd_lifecycle.py',
  'openpilot/starpilot/aol/tests/test_honda_recovery_lifecycle.py',
  'openpilot/starpilot/car/honda/aol.py',
  'openpilot/starpilot/car/honda/stock_intent.py',
  'openpilot/starpilot/longitudinal/c20_shadow.py',
  'openpilot/starpilot/longitudinal/c20_shadow_smoke.py',
  'prebuilt',
  'prebuilt.json',
  'tools/c20_accord11g_long_shadow/C20_CAMPAIGN_REPORT.md',
  'tools/c20_accord11g_long_shadow/README.md',
  'tools/c20_accord11g_long_shadow/__init__.py',
  'tools/c20_accord11g_long_shadow/admission.py',
  'tools/c20_accord11g_long_shadow/bundle.py',
  'tools/c20_accord11g_long_shadow/campaign_gate.py',
  'tools/c20_accord11g_long_shadow/docs/R10-R12_COMBINED_REPORT.md',
  'tools/c20_accord11g_long_shadow/docs/R13_RELEASE_PREP.md',
  'tools/c20_accord11g_long_shadow/docs/R14_SOFTWARE_ONLY_REPORT.md',
  'tools/c20_accord11g_long_shadow/docs/R14_SOFTWARE_RELEASE_RECIPE.md',
  'tools/c20_accord11g_long_shadow/docs/R15_R19_COMBINED_REPORT.md',
  'tools/c20_accord11g_long_shadow/docs/R19_RELEASE_RECIPE.md',
  'tools/c20_accord11g_long_shadow/docs/R20_R25_COMBINED_REPORT.md',
  'tools/c20_accord11g_long_shadow/docs/R25_INSTALLATION_RECIPE.md',
  'tools/c20_accord11g_long_shadow/docs/R25_OFFLINE_CANDIDATE_MANIFEST.json',
  'tools/c20_accord11g_long_shadow/docs/R9_CAMPAIGN_REPORT.md',
  'tools/c20_accord11g_long_shadow/docs/evidence_inventory.md',
  'tools/c20_accord11g_long_shadow/docs/r8_evidence_and_decision.md',
  'tools/c20_accord11g_long_shadow/docs/r9_walkthrough.md',
  'tools/c20_accord11g_long_shadow/docs/release_recipe.md',
  'tools/c20_accord11g_long_shadow/docs/risk_acceptance.md',
  'tools/c20_accord11g_long_shadow/fixtures/example_manifest.json',
  'tools/c20_accord11g_long_shadow/fixtures/native_cycle_schema.json',
  'tools/c20_accord11g_long_shadow/fixtures/r10_platform_receipt.json',
  'tools/c20_accord11g_long_shadow/fixtures/r10_r12_synthetic_capture.json',
  'tools/c20_accord11g_long_shadow/fixtures/r10_r12_synthetic_manifest.json',
  'tools/c20_accord11g_long_shadow/fixtures/r9_decoded_summary.json',
  'tools/c20_accord11g_long_shadow/fixtures/synthetic_trace.json',
  'tools/c20_accord11g_long_shadow/historical_attribution.py',
  'tools/c20_accord11g_long_shadow/historical_audit.py',
  'tools/c20_accord11g_long_shadow/inventory.py',
  'tools/c20_accord11g_long_shadow/native_gap.py',
  'tools/c20_accord11g_long_shadow/native_host.py',
  'tools/c20_accord11g_long_shadow/native_preflight.py',
  'tools/c20_accord11g_long_shadow/native_python_build.py',
  'tools/c20_accord11g_long_shadow/platform_receipt.py',
  'tools/c20_accord11g_long_shadow/policies.py',
  'tools/c20_accord11g_long_shadow/python_mpc.py',
  'tools/c20_accord11g_long_shadow/r19_campaign_gate.py',
  'tools/c20_accord11g_long_shadow/r25_gate.py',
  'tools/c20_accord11g_long_shadow/r25_model_assets.py',
  'tools/c20_accord11g_long_shadow/r25_package.py',
  'tools/c20_accord11g_long_shadow/rawlog_census.py',
  'tools/c20_accord11g_long_shadow/release_gate.py',
  'tools/c20_accord11g_long_shadow/replay.py',
  'tools/c20_accord11g_long_shadow/scenarios.py',
  'tools/c20_accord11g_long_shadow/shadow_advisory.py',
  'tools/c20_accord11g_long_shadow/software_faults.py',
  'tools/c20_accord11g_long_shadow/telemetry_gate.py',
  'tools/c20_accord11g_long_shadow/tests/test_campaign.py',
  'tools/c20_accord11g_long_shadow/tests/test_r10_r13.py',
  'tools/c20_accord11g_long_shadow/tests/test_r14.py',
  'tools/c20_accord11g_long_shadow/tests/test_r15_r19.py',
  'tools/c20_accord11g_long_shadow/tests/test_r8.py',
  'tools/c20_accord11g_long_shadow/tests/test_r9.py',
  'tools/c20_accord11g_long_shadow/tests/test_research.py',
  'tools/c20_accord11g_long_shadow/tests/test_review_remediation.py',
  'tools/ci/tests/test_r25.py',
}

# Exact non-source outputs of the official device build. This is a scope list,
# not build provenance: the release still requires the independent native
# artifact checks and the committed prebuilt receipt.
PANDA_BUILD_PROFILES = frozenset({
  'body_h7', 'panda', 'panda_can_ignition_only', 'panda_h7',
  'panda_h7_can_ignition_only', 'panda_h7_hkg_remote',
  'panda_h7_hkg_remote_can_ignition_only', 'panda_h7_remote',
  'panda_h7_remote_can_ignition_only', 'panda_h7_tesla_wake',
  'panda_h7_tesla_wake_can_ignition_only', 'panda_hkg_remote',
  'panda_hkg_remote_can_ignition_only', 'panda_remote',
  'panda_remote_can_ignition_only', 'panda_tesla_wake',
  'panda_tesla_wake_can_ignition_only',
})
BUILD_OUTPUTS = frozenset({
  'openpilot/common/libparams_c.so',
  'openpilot/selfdrive/controls/lib/longitudinal_mpc_lib/c_generated_code/acados_ocp_solver_pyx.so',
  'openpilot/selfdrive/controls/lib/longitudinal_mpc_lib/c_generated_code/libacados_ocp_solver_long.so',
  'openpilot/selfdrive/locationd/models/generated/libcar.so',
  'openpilot/selfdrive/locationd/models/generated/libpose.so',
  'openpilot/selfdrive/pandad/main.o',
  'openpilot/selfdrive/pandad/panda.o',
  'openpilot/selfdrive/pandad/panda_safety.o',
  'openpilot/selfdrive/pandad/panda_usb.o',
  'openpilot/selfdrive/pandad/pandad',
  'openpilot/selfdrive/pandad/pandad.o',
  'openpilot/selfdrive/pandad/spi.o',
  'openpilot/starpilot/audio/native/libaudio_mixer.so',
  'openpilot/starpilot/flm/_primitive_walk.so',
  'openpilot/starpilot/system/starport/hw/libstarport_encoder.so',
  'openpilot/starpilot/ui/native/_raylib_extra.so',
  'openpilot/system/camerad/camerad',
  'openpilot/system/loggerd/bootlog',
  'openpilot/system/loggerd/encoderd',
  'openpilot/system/loggerd/loggerd',
  'openpilot/tools/replay/libmedia_mux.so',
  'openpilot/tools/replay/replay',
  'openpilot/selfdrive/controls/lib/longitudinal_mpc_lib/c_generated_code/libacados.so',
  'openpilot/selfdrive/controls/lib/longitudinal_mpc_lib/c_generated_code/libblasfeo.so',
  'openpilot/selfdrive/controls/lib/longitudinal_mpc_lib/c_generated_code/libhpipm.so',
  'openpilot/selfdrive/controls/lib/longitudinal_mpc_lib/c_generated_code/libqpOASES_e.so.3.1',
  'msgq_repo/libmsgq.a', 'msgq_repo/libvisionipc.a',
  'msgq_repo/msgq/_ipc.so', 'msgq_repo/msgq/visionipc/_visionipc.so',
  'opendbc_repo/opendbc/can/_raw_value.so',
  'openpilot/cereal/libcereal.a', 'openpilot/cereal/libsocketmaster.a',
  'openpilot/common/libcommon.a', 'openpilot/selfdrive/pandad/libpanda.a',
  'openpilot/system/loggerd/liblogger.a',
  'openpilot/selfdrive/controls/lib/longitudinal_mpc_lib/acados_ocp_long.json',
  'openpilot/selfdrive/controls/lib/longitudinal_mpc_lib/c_generated_code/Makefile',
  'openpilot/selfdrive/controls/lib/longitudinal_mpc_lib/c_generated_code/acados_ocp_solver_pyx.c',
  'openpilot/selfdrive/locationd/models/generated/car.cpp',
  'openpilot/selfdrive/locationd/models/generated/car.h',
  'openpilot/selfdrive/locationd/models/generated/pose.cpp',
  'openpilot/selfdrive/locationd/models/generated/pose.h',
  'openpilot/starpilot/flm/_primitive_walk.binding.json',
  'panda/board/obj/gitversion.h', 'panda/board/obj/version',
  'panda/tests/libpanda/libpanda.so',
  'rednose_repo/rednose/helpers/ekf_sym_pyx.so',
  'rednose_repo/rednose/helpers/libekf_sym.a',
} | {f'panda/board/obj/{profile}.bin.signed' for profile in PANDA_BUILD_PROFILES}
  | {f'panda/board/obj/bootstub.{profile}.bin' for profile in PANDA_BUILD_PROFILES})

FORBIDDEN = {'PubMaster', 'pub_sock', 'send', 'sendall', 'transmit', 'can_send', 'Panda',
             'CarController', 'carcontroller', 'carControl', 'set_safety_mode', 'setSafetyMode',
             'Params', 'put', 'put_bool'}
FORBIDDEN_DYNAMIC = {'__import__', 'import_module', 'eval', 'exec', 'compile'}


def _git(repo: Path, *args: str) -> str:
  # Preserve Git porcelain's leading status column; strip only line endings.
  return subprocess.check_output(['git', '--no-optional-locks', '-C', str(repo), *args], text=True, timeout=15).rstrip('\r\n')


def command_path_audit(path: Path) -> list[str]:
  try:
    tree = ast.parse(path.read_text())
  except (OSError, SyntaxError, UnicodeError) as exc:
    return [f'shadow source invalid: {type(exc).__name__}']
  findings = []
  for node in ast.walk(tree):
    if isinstance(node, ast.Name) and node.id in FORBIDDEN:
      findings.append('forbidden name '+node.id)
    if isinstance(node, ast.Attribute) and node.attr in FORBIDDEN:
      findings.append('forbidden attribute '+node.attr)
    if isinstance(node, ast.Call):
      name = node.func.id if isinstance(node.func, ast.Name) else node.func.attr if isinstance(node.func, ast.Attribute) else ''
      if name in FORBIDDEN_DYNAMIC:
        findings.append('forbidden dynamic call '+name)
    if isinstance(node, ast.Import):
      for alias in node.names:
        if alias.name.startswith(('panda', 'opendbc.safety', 'openpilot.selfdrive.car')):
          findings.append('forbidden import '+alias.name)
    if isinstance(node, ast.ImportFrom) and node.module and node.module.startswith(('panda', 'opendbc.safety', 'openpilot.selfdrive.car')):
      findings.append('forbidden import '+node.module)
    if isinstance(node, ast.ImportFrom):
      for alias in node.names:
        if alias.name in FORBIDDEN or (alias.asname and alias.asname in FORBIDDEN):
          findings.append('forbidden name '+alias.name)
  return sorted(set(findings))


def _artifact_path(repo: Path, name: str) -> bool:
  # Scope eligibility is an explicit release-source allowlist, NOT validation
  # of actual build provenance. A filename suffix or ELF header is insufficient.
  path = Path(name)
  if path.is_absolute() or '..' in path.parts:
    return False
  return name in BUILD_OUTPUTS or name in {str(component) for component in MODEL_COMPONENTS}


def evaluate(repo: Path) -> dict:
  repo = repo.resolve()
  reasons = []
  try:
    head = _git(repo, 'rev-parse', 'HEAD')
    if _git(repo, 'merge-base', START, 'HEAD') != START:
      reasons.append('starting baseline is not the exact ancestor')
    working = _git(repo, 'status', '--porcelain', '--untracked-files=all').splitlines()
    dirty = bool(working)
    changed = set(_git(repo, 'diff', '--name-only', START).splitlines()) | {row[3:] for row in working}
    outside = {name for name in changed - ALLOWED if not _artifact_path(repo, name)}
    if outside:
      reasons.append('out-of-scope changed paths: '+', '.join(sorted(outside)))
    if _git(C19, 'rev-parse', 'HEAD') != C19_SHA or _git(C19, 'status', '--porcelain', '--untracked-files=all'):
      reasons.append('frozen C19 mismatch or dirty')
  except (OSError, subprocess.SubprocessError):
    head, dirty = '', True
    reasons.append('git provenance unavailable')
  findings = sorted(set(command_path_audit(repo / SHADOW) + command_path_audit(repo / SMOKE)))
  if findings:
    reasons.extend(findings)
  try:
    native = qualify(repo)
  except (OSError, ValueError, ImportError) as exc:
    native = {'status': 'BLOCKED', 'reasons': [type(exc).__name__], 'executed_solver': False}
  try:
    from tools.ci.check_prebuilt_receipt import check_receipt
    receipt = check_receipt(repo, head) == head
  except (OSError, ValueError, RuntimeError, ImportError, subprocess.SubprocessError):
    receipt = False
  # A historical log or x86 receipt cannot make any current acceptance gate pass.
  source_ok = not reasons and not dirty
  return {
    'schema_version': 1, 'goal': 'C21 R1–R6 testing-base stock ACC and manual shadow integration',
    'starting_commit': START, 'head': head, 'git': 'PENDING_COMMIT' if dirty else 'CLEAN',
    'source_audit': 'PASS' if not findings else 'FAIL', 'reasons': reasons,
    'PATH_A_INSTALL_SOFTWARE': 'BLOCKED_PRODUCT_BUILD_AND_INSTALLER',
    'PATH_B1_SHADOW_SOFTWARE': 'SOURCE_READY_NATIVE_RUNTIME_UNVERIFIED' if source_ok else 'PENDING_COMMIT_OR_SOURCE_REVIEW',
    'PATH_B2_ACTIVE_LONGITUDINAL': 'NO_GO',
    'ARM64_BUILD': 'UNVERIFIED' if native['status'] == 'READY_FOR_ISOLATED_EXECUTION' else 'BLOCKED',
    'ON_DEVICE_ACCEPTANCE': 'NOT_RUN', 'PHYSICAL_SAFETY': 'UNVERIFIED',
    'product_native_preflight': native, 'exact_prebuilt_receipt': receipt,
    'full_planner_execution': 'NOT_EXECUTED', 'current_product_mpc_execution': 'NOT_EXECUTED',
    'r19_x86_native_mpc': 'HISTORICAL_SYNTHETIC_RECEIPT_ONLY',
    'installable': False, 'actuation': 'NONE',
  }


if __name__ == '__main__':
  parser = argparse.ArgumentParser(description=__doc__)
  parser.add_argument('--repo', type=Path, default=Path.cwd())
  args = parser.parse_args()
  print(json.dumps(evaluate(args.repo), sort_keys=True, indent=2))
