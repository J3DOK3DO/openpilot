"""Reject source changes outside this additive offline package."""
from pathlib import Path
import subprocess

BASE = 'a567ef0fd00a66486ade4d555ccd1486ec9d01b3'
PACKAGE = 'tools/c22_accord11g_full_long_sil/'
FORBIDDEN = ('PubMaster(', 'SubMaster(', 'sendcan', 'CANPacker', 'CarController(',
             'Panda(', 'Params(', 'CarController.update(', 'openpilotLongitudinalControl = True')


def check(root: Path) -> None:
  def git(*args):
    return subprocess.run(('git', *args), cwd=root, capture_output=True, text=True, check=True).stdout.strip()
  if git('rev-parse', BASE) != BASE or git('merge-base', BASE, 'HEAD') != BASE:
    raise RuntimeError('frozen baseline is not ancestor')
  changed = set(git('diff', '--name-only', BASE).splitlines())
  changed.update(git('ls-files', '--others', '--exclude-standard').splitlines())
  if any(not path.startswith(PACKAGE) for path in changed):
    raise RuntimeError(f'protected source changed: {sorted(changed)}')
  for path in changed:
    if Path(path).suffix == '.py' and Path(path).name not in ('source_gate.py', 'test_offline.py'):
      source = (root / path).read_text()
      if any(token in source for token in FORBIDDEN):
        raise RuntimeError(f'forbidden API in {path}')
