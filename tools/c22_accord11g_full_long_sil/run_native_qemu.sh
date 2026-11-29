#!/usr/bin/env bash
# C22 external suggested launcher; stage outside Git until Codex implementation closes.
set -euo pipefail
repo_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd -P)"
base=a567ef0fd00a66486ade4d555ccd1486ec9d01b3
c21=/home/jdkd/C21_R27_TESTING_INTEGRATION_20261129
git_common="$(git -C "$repo_root" rev-parse --path-format=absolute --git-common-dir)"
scenario="${1:-highway_free_flow}"
case "$scenario" in
  highway_free_flow|stable_lead|slowing_cut_in|lead_loss|model_stop_brake|stop_go|stale_radar_can|stock_aeb|disengagement|low_speed|solver_error|rapid_grade|--native-tests) ;;
  *) echo "Unknown synthetic fixture" >&2; exit 2 ;;
esac
if [[ "$repo_root" == /data/openpilot || "$repo_root" == /data/openpilot/* ]];then
  echo "REFUSE: physical Comma installation" >&2
  exit 44
fi
test "$(git -C "$c21" rev-parse HEAD)" = "$base" || { echo "REFUSE: frozen C21 baseline SHA mismatch" >&2; exit 45; }
test -L "$c21/.venv-linux-arm64/bin/python" || { echo "REFUSE: missing frozen C21 ARM64 runtime" >&2; exit 46; }
git -C "$repo_root" merge-base --is-ancestor "$base" HEAD || { echo "REFUSE: non-C21 worktree" >&2; exit 47; }
args=(-m tools.c22_accord11g_full_long_sil.runner --offline-simulation --scenario "$scenario" --native)
if [[ "$scenario" == --native-tests ]];then
  args=(-m unittest -v tools.c22_accord11g_full_long_sil.test_native)
fi
out="$(mktemp)"
trap 'rm -f "$out"' EXIT
docker run --rm --network none --read-only --tmpfs /tmp:rw,size=256m \
  --platform linux/arm64 --user "$(id -u):$(id -g)" \
  -e PYTHONDONTWRITEBYTECODE=1 -e PARAMS_ROOT=/tmp/c22_sil_params \
  -e C22_NATIVE_TEST=1 -e PYTHONPATH=/src:/src/opendbc_repo:/src/msgq_repo \
  -v "$c21:/work:ro" -v "$repo_root:/src:ro" \
  -v "$repo_root:$repo_root:ro" -v "$git_common:$git_common:ro" \
  -w /src openpilot-local-arm64-builder:latest \
  /work/.venv-linux-arm64/bin/python "${args[@]}" > "$out"
if [[ "$scenario" == --native-tests ]];then cat "$out";exit 0;fi
python3 - "$out" <<'PY'
import json,sys
with open(sys.argv[1]) as stream: result=json.load(stream)
rows=result['cycles']
native=[r for r in rows if r['status']=='NATIVE_CALCULATION']
if result.get('label')!='HYPOTHETICAL/NON_ACTUATING' or not native or any(r.get('solver_status')!=0 for r in native):
 raise SystemExit('HOLD: no valid actual native MPC calculations')
print(json.dumps(result,indent=2,sort_keys=True))
PY
