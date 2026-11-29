"""Compact deterministic summary of all named synthetic scenarios."""
import argparse
import json

from .runner import run
from .scenarios import cases


def main():
  parser = argparse.ArgumentParser()
  parser.add_argument('--offline-simulation', action='store_true', required=True)
  parser.add_argument('--native', action='store_true')
  args = parser.parse_args()
  output = {}
  for name, samples in cases().items():
    result = run(samples, native=args.native)
    rows = result['cycles']
    output[name] = dict(cycles=len(rows), native_cycles=sum(r['status'] == 'NATIVE_CALCULATION' for r in rows),
                        vetoes=[dict(tick_ns=r['tick_ns'], reason=r['reason']) for r in rows if r['status'] == 'VETO'],
                        final_speed_mps=rows[-1]['input_speed_mps'],
                        final_gap_m=rows[-1]['lead_gap_m'],
                        final_target_accel_mps2=rows[-1].get('target_accel_mps2'),
                        final_hypothetical_accel_mps2=rows[-1]['hypothetical_accel_mps2'],
                        final_target_jerk_mps3=rows[-1].get('target_jerk_mps3'),
                        final_follow_seconds=rows[-1].get('follow_seconds'),
                        final_should_stop=rows[-1].get('should_stop'),
                        native_solver_statuses=sorted({r['solver_status'] for r in rows if r['solver_status'] is not None}))
  print(json.dumps(dict(label=result['label'], source_sha=result['source_sha'], base_sha=result['base_sha'],
                        mode=result['mode'], caveat=result['caveat'], scenarios=output), indent=2, sort_keys=True))


if __name__ == '__main__':
  main()
