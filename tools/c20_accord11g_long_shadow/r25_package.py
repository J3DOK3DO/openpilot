"""Offline exact-commit package gate. A source archive is never an installable release."""
from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
import re
import subprocess
import tarfile

from .native_preflight import elf_machine
from .r25_gate import START, _git, evaluate, BUILD_OUTPUTS
from .r25_model_assets import MODEL_COMPONENTS, verify_models

MAX_ARCHIVE = 1_500_000_000
ROOT = Path('openpilot/selfdrive/controls/lib/longitudinal_mpc_lib/c_generated_code')
REQUIRED_ARM = (ROOT / 'acados_ocp_solver_pyx.so', ROOT / 'libacados.so',
                ROOT / 'libacados_ocp_solver_long.so', ROOT / 'libblasfeo.so', ROOT / 'libhpipm.so',
                ROOT / 'libqpOASES_e.so.3.1')
REQUIRED_MODELS = MODEL_COMPONENTS  # Genuine shipped CH3/DM numbered chunks and integrity sidecars.


def _digest(path: Path) -> str:
  sha = hashlib.sha256()
  with path.open('rb') as stream:
    while block := stream.read(1024 * 1024):
      sha.update(block)
  return sha.hexdigest()


def _build_artifact(repo: Path, name: str) -> bool:
  if type(name) is not str:
    return False
  path = Path(name)
  if path.is_absolute() or '..' in path.parts:
    return False
  # Only the exact declared device build outputs and catalog-pinned model
  # files are eligible for an archive build receipt. Extension alone is unsafe.
  if name not in BUILD_OUTPUTS and name not in {str(component) for component in MODEL_COMPONENTS}:
    return False
  full = repo / path
  return full.is_file() and not full.is_symlink()


def _unique_object(pairs: list[tuple[str, object]]) -> dict:
  result = {}
  for key, value in pairs:
    if key in result:
      raise ValueError('duplicate build receipt key')
    result[key] = value
  return result


def _changed_paths(repo: Path, older: str, newer: str) -> set[str]:
  # NUL termination prevents Git's quoted-path display from hiding a filename.
  return set(filter(None, _git(repo, 'diff', '--no-ext-diff', '--no-textconv', '--ignore-submodules=none',
                               '--no-renames', '--name-only', '-z', older, newer).split('\0')))


def _committed_artifact(repo: Path, head: str, name: str, sha256: str) -> bool:
  if not _build_artifact(repo, name) or type(sha256) is not str or re.fullmatch(r'[0-9a-f]{64}', sha256) is None:
    return False
  # A clean worktree can still have smudge filters. Bind the bytes being hashed
  # to the regular blob Git will put into the release archive.
  tree = _git(repo, 'ls-tree', head, '--', name)
  metadata, separator, tree_name = tree.partition('\t')
  if not separator or tree_name != name:
    return False
  fields = metadata.split()
  if len(fields) != 3 or fields[0] not in ('100644', '100755') or fields[1] != 'blob':
    return False
  return _git(repo, 'hash-object', '--no-filters', name) == fields[2] and _digest(repo / name) == sha256


def candidate(repo: Path, build_receipt: Path | None = None) -> dict:
  repo = repo.resolve()
  gate = evaluate(repo)
  reasons = []
  if gate['git'] != 'CLEAN' or gate['head'] == START:
    reasons.append('exact C21 implementation commit pending')
  if gate['source_audit'] != 'PASS' or gate['reasons']:
    reasons.append('source or provenance gate rejected')
  if not gate['exact_prebuilt_receipt']:
    reasons.append('exact-commit prebuilt receipt missing or stale')
  for path in REQUIRED_ARM:
    full = repo / path
    if full.is_symlink() or elf_machine(full) != 'aarch64':
      reasons.append(f'ARM64 product binary absent or incompatible: {path}')
  # A chunked shipped model is an installable input only when every part and
  # its sidecar match the catalog pin; never materialize or modify the worktree.
  reasons.extend(verify_models(repo))
  if build_receipt is None:
    reasons.append('independent product build receipt not supplied')
  else:
    try:
      receipt = json.loads(build_receipt.read_text(), object_pairs_hook=_unique_object)
      if type(receipt) is not dict or set(receipt) != {'schema_version', 'source_revision', 'revision', 'build_system', 'build_exit', 'architecture', 'artifacts_sha256'}:
        raise ValueError('invalid build receipt fields')
      artifacts = receipt['artifacts_sha256']
      source_revision = receipt['source_revision']
      if (type(source_revision) is not str or re.fullmatch(r'[0-9a-f]{40}', source_revision) is None or
          type(artifacts) is not dict or len(artifacts) > 500):
        raise ValueError('invalid build receipt source or artifact inventory')
      names = set(artifacts)
      product_line = _git(repo, 'rev-list', '--parents', '-n', '1', gate['head']).split()
      source_line = _git(repo, 'rev-list', '--parents', '-n', '1', source_revision).split()
      if (len(product_line) != 2 or product_line[0] != gate['head'] or product_line[1] != source_revision or
          len(source_line) != 2 or source_line[0] != source_revision or source_revision == START or
          _git(repo, 'merge-base', START, source_revision) != START):
        reasons.append('product build receipt source lineage mismatch')
      else:
        source_changes = _changed_paths(repo, source_line[1], source_revision)
        changed = _changed_paths(repo, source_revision, gate['head'])
        markers = {'prebuilt', 'prebuilt.json'}
        required = {str(p) for p in (*REQUIRED_ARM, *REQUIRED_MODELS)}
        if (not source_changes or source_changes & (BUILD_OUTPUTS | {str(p) for p in MODEL_COMPONENTS} | markers) or
            type(receipt['schema_version']) is not int or receipt['schema_version'] != 1 or
            type(receipt['revision']) is not str or receipt['revision'] != gate['head'] or
            type(receipt['build_exit']) is not int or receipt['build_exit'] != 0 or
            receipt['build_system'] != 'scons' or receipt['architecture'] != 'aarch64' or
            # Required inputs may predate this product commit. Every other
            # receipt entry must correspond to an output changed by this build.
            names != ((changed - markers) | required) or
            any(not _build_artifact(repo, name) for name in changed - markers) or
            any(not _committed_artifact(repo, gate['head'], name, artifacts[name]) for name in names)):
          reasons.append('product build receipt mismatch')
    except (OSError, ValueError, TypeError, KeyError, subprocess.SubprocessError):
      reasons.append('product build receipt unavailable or malformed')
  # The full release build has additional dependencies; this only admits packaging.
  return {'schema_version': 1, 'revision': gate['head'], 'status': 'PACKAGE_ELIGIBLE_UNVERIFIED_DEVICE' if not reasons else 'BLOCKED',
          'reasons': reasons, 'installable': False, 'on_device_acceptance': 'NOT_RUN', 'active_longitudinal': 'NO_GO'}


def build(repo: Path, output: Path, build_receipt: Path | None = None) -> dict:
  result = candidate(repo, build_receipt)
  if result['status'] != 'PACKAGE_ELIGIBLE_UNVERIFIED_DEVICE':
    raise ValueError('; '.join(result['reasons']))
  repo = repo.resolve()
  output = output.resolve()
  if output.is_relative_to(repo) or output.exists() or output.parent.is_symlink():
    raise ValueError('output must be a new path outside the checkout')
  # Git archives committed sources only. No working-tree bytes can enter this archive.
  try:
    subprocess.run(['git', '-C', str(repo), 'archive', '--format=tar', '--output='+str(output), result['revision']],
                   check=True, timeout=120)
    if not output.is_file() or output.stat().st_size > MAX_ARCHIVE:
      raise ValueError('archive absent or exceeds bounded size')
    record = {**result, 'archive_sha256': _digest(output), 'archive_bytes': output.stat().st_size,
              'classification': 'OFFLINE_PACKAGE_UNVERIFIED_INSTALLATION'}
    output.with_suffix(output.suffix + '.json').write_text(json.dumps(record, sort_keys=True, indent=2)+'\n')
    return record
  except BaseException:
    output.unlink(missing_ok=True)
    raise


def verify(output: Path) -> dict:
  sidecar = output.with_suffix(output.suffix + '.json')
  record = json.loads(sidecar.read_text())
  if (record.get('classification') != 'OFFLINE_PACKAGE_UNVERIFIED_INSTALLATION' or record.get('installable') is not False or
      not output.is_file() or output.is_symlink() or output.stat().st_size != record.get('archive_bytes') or
      output.stat().st_size > MAX_ARCHIVE or _digest(output) != record.get('archive_sha256')):
    raise ValueError('archive identity or classification mismatch')
  with tarfile.open(output, 'r:') as archive:
    names = set()
    links = []
    total = 0
    for member in archive:
      path = Path(member.name)
      if (member.name in names or path.is_absolute() or '..' in path.parts or
          not (member.isfile() or member.issym() or member.isdir()) or member.size > MAX_ARCHIVE):
        raise ValueError('unsafe or duplicate archive member')
      total += member.size
      if total > MAX_ARCHIVE:
        raise ValueError('archive expanded size exceeds bound')
      if member.issym():
        target = Path(member.linkname)
        if target.is_absolute():
          raise ValueError('absolute archive symlink')
        stack = list(path.parent.parts)
        for part in target.parts:
          if part == '..':
            if not stack:
              raise ValueError('escaping archive symlink')
            stack.pop()
          elif part != '.':
            stack.append(part)
        links.append('/'.join(stack))
      names.add(member.name)
    if any(target not in names for target in links):
      raise ValueError('archive symlink target absent')
    if not all(str(path) in names for path in (*REQUIRED_ARM, *REQUIRED_MODELS)):
      raise ValueError('required product artifacts absent from archive')
  return record


if __name__ == '__main__':
  parser = argparse.ArgumentParser(description=__doc__)
  parser.add_argument('action', choices=('candidate', 'build', 'verify'))
  parser.add_argument('--repo', type=Path, default=Path.cwd())
  parser.add_argument('--output', type=Path)
  parser.add_argument('--build-receipt', type=Path)
  args = parser.parse_args()
  if args.action != 'candidate' and args.output is None:
    parser.error('--output required')
  result = candidate(args.repo, args.build_receipt) if args.action == 'candidate' else build(args.repo, args.output, args.build_receipt) if args.action == 'build' else verify(args.output)
  print(json.dumps(result, sort_keys=True, indent=2))
