#!/usr/bin/env bash
# Manual entry point: physical inventory before any project Python import.
set -euo pipefail
repo_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd -P)"
case "$repo_root" in /data/openpilot|/data/openpilot/*) echo 'REFUSE: device path' >&2; exit 44;; esac
[[ ! -e /data/openpilot && ! -e /data/params ]] || { echo 'REFUSE: Comma device' >&2; exit 44; }
c22_dir="$repo_root/tools/c22_accord11g_full_long_sil"
[[ -d "$c22_dir" && ! -L "$c22_dir" ]] || { echo 'HOLD: original package absent' >&2; exit 48; }
count=0
for entry in "$c22_dir"/* "$c22_dir"/.[!.]* "$c22_dir"/..?*; do
  [[ -e "$entry" || -L "$entry" ]] || continue
  [[ -f "$entry" && ! -L "$entry" ]] || { echo "HOLD: unsafe original package entry: $entry" >&2; exit 49; }
  case "${entry##*/}" in
    ARCHITECTURE.md|__init__.py|contract.py|matrix.py|run_native_qemu.sh|runner.py|scenarios.py|source_gate.py|test_native.py|test_offline.py) ;;
    *) echo "HOLD: unreviewed original package entry: $entry" >&2; exit 50;;
  esac
  count=$((count + 1))
done
[[ "$count" == 10 ]] || { echo 'HOLD: original package inventory incomplete' >&2; exit 51; }
for parent in "$repo_root/tools" "$repo_root/openpilot/starpilot/longitudinal"; do
  for entry in "$parent"/c22_rcm_* "$parent"/.c22_rcm_* "$parent"/*.so "$parent"/*.pyc "$parent"/.*.so "$parent"/.*.pyc; do
    [[ -e "$entry" || -L "$entry" ]] || continue
    [[ -f "$entry" && ! -L "$entry" ]] || { echo "HOLD: unsafe E-G entry: $entry" >&2; exit 52; }
    case "${entry#"$repo_root/"}" in
      tools/c22_rcm_offline_replay.sh|tools/c22_rcm_evaluator_test.py|tools/c22_rcm_eg_architecture.md|openpilot/starpilot/longitudinal/c22_rcm_evaluator.py) ;;
      *) echo "HOLD: unreviewed E-G entry: $entry" >&2; exit 53;;
    esac
  done
  if [[ -d "$parent/__pycache__" ]]; then
    for entry in "$parent/__pycache__"/c22_rcm_*; do
      [[ ! -e "$entry" && ! -L "$entry" ]] || { echo "HOLD: E-G bytecode: $entry" >&2; exit 54; }
    done
  fi
done
for rel in tools/c22_rcm_offline_replay.sh tools/c22_rcm_evaluator_test.py tools/c22_rcm_eg_architecture.md openpilot/starpilot/longitudinal/c22_rcm_evaluator.py; do
  [[ -f "$repo_root/$rel" && ! -L "$repo_root/$rel" ]] || { echo "HOLD: missing reviewed E-G file: $rel" >&2; exit 55; }
done
export PYTHONDONTWRITEBYTECODE=1
export PYTHONPATH="$repo_root:$repo_root/opendbc_repo:$repo_root/msgq_repo"
python_bin=python3
if [[ -x /work/.venv-linux-arm64/bin/python ]]; then python_bin=/work/.venv-linux-arm64/bin/python; fi
exec "$python_bin" -B -m openpilot.starpilot.longitudinal.c22_rcm_evaluator "$@"
