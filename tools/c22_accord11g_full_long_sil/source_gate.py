"""Fail-closed, exact-file C22 offline simulation admission.

A scope check is defense-in-depth, not a replacement for independent source
review, native testing or physical safety qualification. No active longitudinal.
"""
from __future__ import annotations

import ast
import hashlib
from pathlib import Path
import subprocess
from collections.abc import Iterable

from tools.c20_accord11g_long_shadow.r25_gate import BUILD_OUTPUTS, MODEL_COMPONENTS

BASE = 'a567ef0fd00a66486ade4d555ccd1486ec9d01b3'
PACKAGE = 'tools/c22_accord11g_full_long_sil/'
ORIGINAL_FILES = frozenset(PACKAGE + name for name in (
  'ARCHITECTURE.md', '__init__.py', 'contract.py', 'matrix.py',
  'run_native_qemu.sh', 'runner.py', 'scenarios.py', 'source_gate.py',
  'test_native.py', 'test_offline.py',
))
EG_FILES = frozenset((
  'openpilot/starpilot/longitudinal/c22_rcm_evaluator.py',
  'tools/c22_rcm_offline_replay.sh',
  'tools/c22_rcm_evaluator_test.py',
  'tools/c22_rcm_eg_architecture.md',
))
REVIEWED_FILES = ORIGINAL_FILES | EG_FILES
# Exact output catalog from the independently reviewed R25 native build contract.
PRODUCT_FILES = frozenset(set(BUILD_OUTPUTS) | {str(p) for p in MODEL_COMPONENTS} | {'prebuilt', 'prebuilt.json'})
LAUNCHER = PACKAGE + 'run_native_qemu.sh'
LAUNCHER_SHA256 = 'c555da7833a2b3c595119dbce2ac158c09ecd7778353dc35d0f5105e784eab23'
EG_LAUNCHER = 'tools/c22_rcm_offline_replay.sh'
EG_LAUNCHER_SHA256 = 'f0ad4d1d967d39dcb7cdec017bd82004f90a9ccf4ef5255b4af1563e0dde0cc0'
FORBIDDEN = ('PubMaster(', 'SubMaster(', 'sendcan', 'CANPacker', 'CarController(',
             'Panda(', 'Params(', 'CarController.update(', 'openpilotLongitudinalControl = True')
FORBIDDEN_CALL_NAMES = frozenset(('PubMaster', 'SubMaster', 'Panda', 'Params',
                                  'CarController', 'CANPacker', 'exec', 'eval', '__import__'))
FORBIDDEN_CALL_ATTRIBUTES = frozenset(('sendcan', 'can_send', 'set_safety_mode',
                                       'setSafetyMode', 'transmit', 'PubMaster', 'SubMaster',
                                       'Panda', 'Params', 'CANPacker', 'CarController'))


def admit_changed_paths(names: Iterable[str]) -> None:
  """Require the exact independently reviewed C22 tool set; no extra scripts."""
  actual = set(names)
  extra = sorted(actual - REVIEWED_FILES - PRODUCT_FILES)
  missing = sorted(REVIEWED_FILES - actual)
  if extra or missing:
    raise RuntimeError(f'unreviewed C22 paths or missing reviewed files: extra={extra}, missing={missing}')
  if actual & PRODUCT_FILES and 'prebuilt.json' not in actual:
    raise RuntimeError('native product outputs require exact prebuilt receipt')


def check_launcher(path: Path) -> None:
  """Bind the execution-capable shell launcher to its reviewed content digest."""
  if not path.is_file() or path.is_symlink():
    raise RuntimeError('offline native launcher missing or symlinked')
  if hashlib.sha256(path.read_bytes()).hexdigest() != LAUNCHER_SHA256:
    raise RuntimeError('offline native launcher has not been reviewed')


def check_python(path: Path) -> None:
  """Detect direct prohibited calls even in the gate and its own test modules."""
  if not path.is_file() or path.is_symlink():
    raise RuntimeError(f'unsafe missing or symlinked Python source: {path}')
  try:
    tree = ast.parse(path.read_text())
  except (OSError, UnicodeError, SyntaxError) as exc:
    raise RuntimeError(f'invalid C22 Python source: {path}') from exc
  for node in ast.walk(tree):
    if not isinstance(node, ast.Call):
      continue
    if isinstance(node.func, ast.Name) and node.func.id in FORBIDDEN_CALL_NAMES:
      raise RuntimeError(f'forbidden call {node.func.id} in {path}')
    if isinstance(node.func, ast.Attribute) and node.func.attr in FORBIDDEN_CALL_ATTRIBUTES:
      raise RuntimeError(f'forbidden call {node.func.attr} in {path}')


def check_physical_inventory(package_dir: Path) -> None:
  """Audit every physical directory entry, including Git-ignored modules and caches.

  Must also run from the shell launcher BEFORE any Python package import.
  """
  if not package_dir.is_dir() or package_dir.is_symlink():
    raise RuntimeError('offline C22 package directory absent or symlinked')
  expected = {Path(name).name for name in ORIGINAL_FILES}
  found = set()
  for entry in package_dir.iterdir():
    if entry.is_symlink() or not entry.is_file():
      raise RuntimeError(f'unexpected directory or symlink: {entry}')
    found.add(entry.name)
  if found != expected:
    raise RuntimeError(f'physical offline file inventory changed: extra={sorted(found-expected)}, missing={sorted(expected-found)}')


def check_eg_inventory(root: Path) -> None:
  """Reject shadow modules and ignored E-G artifacts before native imports."""
  by_parent: dict[Path, set[str]] = {}
  for name in EG_FILES:
    p = root / name
    if not p.is_file() or p.is_symlink():
      raise RuntimeError(f'missing or symlinked reviewed E-G file: {name}')
    by_parent.setdefault(p.parent, set()).add(p.name)
  for parent, expected in by_parent.items():
    found = {p.name for p in parent.iterdir() if p.name.startswith('c22_rcm_') or
             p.name.startswith('.c22_rcm_') or p.suffix in ('.so', '.pyc')}
    if found != expected:
      raise RuntimeError(f'unreviewed E-G physical file: extra={sorted(found-expected)}, missing={sorted(expected-found)}')
    cache = parent / '__pycache__'
    if cache.exists() and any(p.name.startswith('c22_rcm_') for p in cache.iterdir()):
      raise RuntimeError('E-G bytecode cache is forbidden')


def check(root: Path) -> None:
  root = root.resolve()
  def git(*args: str) -> str:
    # Preserve porcelain leading status columns; remove only Git line endings.
    return subprocess.run(('git', *args), cwd=root, capture_output=True,
                          text=True, check=True, timeout=20).stdout.rstrip(chr(13) + chr(10))

  if git('rev-parse', BASE) != BASE or git('merge-base', BASE, 'HEAD') != BASE:
    raise RuntimeError('frozen C21 baseline is not an ancestor')
  changed = set(git('diff', '--name-only', BASE).splitlines())
  changed.update(git('ls-files', '--others', '--exclude-standard').splitlines())
  admit_changed_paths(changed)
  # The native outputs may be admitted ONLY from a clean direct-child product
  # commit of the reviewed source commit, with exact product-only delta.
  if changed & PRODUCT_FILES:
    if git('status', '--porcelain', '--untracked-files=all'):
      raise RuntimeError('unsealed or dirty native product checkout')
    source_parent = git('rev-parse', 'HEAD^')
    source_paths = set(git('diff', '--name-only', BASE, source_parent).splitlines())
    product_paths = set(git('diff', '--name-only', source_parent, 'HEAD').splitlines())
    if source_paths != REVIEWED_FILES or not product_paths or 'prebuilt.json' not in product_paths or product_paths - PRODUCT_FILES:
      raise RuntimeError('unapproved source/product commit split or missing prebuilt receipt')
  check_physical_inventory(root / PACKAGE)
  check_eg_inventory(root)
  for name in sorted(REVIEWED_FILES):
    p = root / name
    if not p.is_file() or p.is_symlink():
      raise RuntimeError(f'missing or symlinked reviewed C22 file: {name}')
    if p.suffix == '.py':
      check_python(p)
      # Static source audit is deliberately secondary to AST and exact scope.
      if p.name not in ('source_gate.py', 'test_offline.py'):
        if any(token in p.read_text() for token in FORBIDDEN):
          raise RuntimeError(f'forbidden API in {name}')
  check_launcher(root / LAUNCHER)
  if hashlib.sha256((root / EG_LAUNCHER).read_bytes()).hexdigest() != EG_LAUNCHER_SHA256:
    raise RuntimeError('E-G offline launcher has not been reviewed')
