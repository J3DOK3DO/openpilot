"""Run only inside the isolated ARM64 builder with C22_NATIVE_TEST=1."""
import os
import unittest

from tools.c22_accord11g_full_long_sil.runner import NativeStack, run
from tools.c22_accord11g_full_long_sil.scenarios import cases, frame


@unittest.skipUnless(os.getenv('C22_NATIVE_TEST') == '1', 'requires offline ARM64 native builder')
class NativeCalculationTests(unittest.TestCase):
  def test_real_planner_mpc_and_controller_execute(self):
    for name in ('highway_free_flow', 'stable_lead', 'slowing_cut_in', 'lead_loss',
                 'stop_go', 'low_speed', 'rapid_grade'):
      with self.subTest(name=name):
        rows = run(cases()[name], native=True)['cycles']
        calculated = [row for row in rows if row['status'] == 'NATIVE_CALCULATION']
        self.assertTrue(calculated, rows)
        self.assertTrue(all(row['solver_status'] == 0 for row in calculated))
        self.assertTrue(all(row['hypothetical_accel_mps2'] is not None for row in calculated))

  def test_faults_clear_output_and_require_fresh_recovery(self):
    for name in ('stale_radar_can', 'stock_aeb', 'disengagement', 'solver_error', 'model_stop_brake'):
      with self.subTest(name=name):
        rows = run(cases()[name], native=True)['cycles']
        vetoes = [row for row in rows if row['status'] == 'VETO']
        self.assertTrue(vetoes, rows)
        self.assertTrue(all(row['hypothetical_accel_mps2'] is None for row in vetoes))
        self.assertTrue(all(row['solver_status'] is None for row in vetoes))
        for index, row in enumerate(rows[:-1]):
          if row['status'] == 'VETO' and row.get('reason') != 'recovery_confirmation':
            self.assertEqual(rows[index + 1]['status'], 'VETO')

  def test_nonzero_solver_status_is_never_reported_as_success(self):
    stack = NativeStack()
    first = stack.calculate(frame('solver_status_double', 1))
    self.assertEqual(first['solver_status'], 0)
    real_solver = stack.solver_observer.native
    class FailingSolve:
      def __getattr__(self, name):
        return getattr(real_solver, name)
      def solve(self):
        return 1
    stack.solver_observer.native = FailingSolve()
    with self.assertRaisesRegex(RuntimeError, 'native_solver_status_1'):
      stack.calculate(frame('solver_status_double', 2))


if __name__ == '__main__':
  unittest.main()
