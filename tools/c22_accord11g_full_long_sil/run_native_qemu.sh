#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
repo_root="$(pwd -P)"
git_common="$(git rev-parse --path-format=absolute --git-common-dir)"
scenario="${1:-highway_free_flow}"
case "$scenario" in
  highway_free_flow|stable_lead|slowing_cut_in|lead_loss|model_stop_brake|stop_go|stale_radar_can|stock_aeb|disengagement|low_speed|solver_error|rapid_grade) ;;
  *) echo 'Unknown synthetic scenario' >&2; exit 2 ;;
esac
docker run --rm --platform linux/arm64 --network none --read-only --tmpfs /tmp \
  -v "$repo_root:$repo_root:ro" -v "$git_common:$git_common:ro" -w "$repo_root" \
  -e "PYTHONPATH=$repo_root:$repo_root/opendbc_repo:$repo_root/msgq_repo" \
  -e GIT_CONFIG_COUNT=1 -e GIT_CONFIG_KEY_0=safe.directory -e "GIT_CONFIG_VALUE_0=$repo_root" \
  openpilot-local-arm64-builder:latest \
  python3 -m tools.c22_accord11g_full_long_sil.runner --offline-simulation --scenario "$scenario" --native
