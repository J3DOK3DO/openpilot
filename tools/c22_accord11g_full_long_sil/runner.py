"""Finite, offline calculation runner; never constructs a vehicle output message."""
import argparse
import json
import math
from pathlib import Path
import subprocess
from unittest.mock import patch

from .contract import SERVICES, Sample, admit
from .scenarios import cases
from .source_gate import check

ROOT = Path(__file__).resolve().parents[2]
MAX_CYCLES = 256
LABEL = 'HYPOTHETICAL/NON_ACTUATING'


class NativeUnavailable(RuntimeError):
  pass


class ObservedSolver:
  """Transparent native-solve status witness, including a solve followed by reset."""
  def __init__(self, native):
    self.native = native
    self.last_status = None
  def __getattr__(self, name):
    return getattr(self.native, name)
  def solve(self):
    self.last_status = int(self.native.solve())
    return self.last_status


class NativeStack:
  def __init__(self):
    try:
      from openpilot.cereal import messaging
      from opendbc.car import structs
      from openpilot.selfdrive.controls.lib.longitudinal_planner import LongitudinalPlanner
      from openpilot.selfdrive.controls.lib.longcontrol import LongControl, LongCtrlState
      from opendbc.car.interfaces import ACCEL_MIN, ACCEL_MAX
    except (ImportError, OSError) as e:
      raise NativeUnavailable(f'native dependency unavailable: {type(e).__name__}: {e}') from e
    self.messaging = messaging
    self.LongitudinalPlanner = LongitudinalPlanner
    self.LongControl = LongControl
    self.LongCtrlState = LongCtrlState
    self.limits = (ACCEL_MIN, ACCEL_MAX)
    # This CarParams object exists only in Python memory. It never enters Params or IPC.
    self.cp = structs.CarParams.new_message()
    self.cp.brand = 'honda'
    self.cp.carFingerprint = 'HONDA_ACCORD_11G'
    self.cp.flags = 132  # Frozen get_non_essential_params: Bosch plus CANFD.
    self.cp.mass = 1713.139404296875
    self.cp.centerToFront = 1.1036999225616455
    self.cp.wheelbase = 2.8299999237060547
    self.cp.steerRatio = 16.700000762939453
    self.cp.longitudinalActuatorDelay = .05
    self.cp.stopAccel = -2.0
    self.cp.longitudinalTuning.kiBP = [0., 5., 35.]
    self.cp.longitudinalTuning.kiV = [1.2, .8, .5]
    setattr(self.cp, 'openpilotLongitudinalControl', True)
    self.cp.pcmCruise = False
    self.reset()

  def reset(self):
    self.planner = None
    self.solver_observer = None
    self.control = self.LongControl(self.cp)

  def _bus(self, s: Sample):
    events = {name: self.messaging.new_message(name, valid=True) for name in SERVICES}
    model = events['modelV2'].modelV2
    model.timestampEof = s.stamps['modelV2']
    model.velocity.x = [s.speed_mps] * 33
    model.position.x = [float(i * 5) for i in range(33)]
    model.position.y = [0.] * 33
    model.orientationRate.z = [0.] * 33
    model.action.shouldStop = s.model_stop
    model.action.desiredAcceleration = -1.0 if s.model_stop else 0.0
    cs = events['carState'].carState
    cs.vEgo = s.speed_mps
    cs.aEgo = s.accel_mps2
    cs.vCruise = s.cruise_kph
    cs.canValid = s.can_valid
    cs.canTimeout = s.can_timeout
    cs.standstill = s.speed_mps < .01
    cs.gasPressed = s.gas
    cs.brakePressed = s.brake
    cs.steeringAngleDeg = s.steering_angle_deg
    cc = events['carControl'].carControl
    cc.enabled = True
    cc.longActive = True
    cc.orientationNED = [0., s.pitch_rad, 0.]
    events['vehicleParameters'].vehicleParameters.roll = s.roll_rad
    events['vehicleParameters'].vehicleParameters.angleOffsetDeg = s.angle_offset_deg
    events['controlsState'].controlsState.longControlState = self.LongCtrlState.pid
    events['selfdriveState'].selfdriveState.enabled = True
    events['selfdriveState'].selfdriveState.experimentalMode = s.model_stop
    lead = events['radarState'].radarState.leadOne
    lead.present = s.lead_m is not None
    lead.radar = lead.present
    lead.dRel = s.lead_m or 0.
    lead.vLead = s.lead_speed_mps
    lead.vRel = s.lead_speed_mps - s.speed_mps
    lead.aLeadK = 0.
    lead.aLeadTau = 1.5
    lead.modelProb = .95 if lead.present else 0.
    payloads = {name: getattr(self.messaging.log_from_bytes(message.to_bytes()), name)
                for name, message in events.items()}
    class Bus:
      def __init__(self):
        self.logMonoTime = s.stamps
        self.valid = dict.fromkeys(SERVICES, True)
        self.alive = dict.fromkeys(SERVICES, True)
      def __getitem__(self, name):
        return payloads[name]
      def all_checks(self, names):
        return all(self.valid.get(name, False) and self.alive.get(name, False) for name in names)
    return Bus(), payloads['carState']

  def calculate(self, s: Sample) -> dict:
    if self.planner is None:
      from openpilot.starpilot.audio import departure_alert
      class NoSavedSettings:
        def get(self, *args, **kwargs):
          raise RuntimeError('saved settings are unavailable in offline simulation')
      constructor = departure_alert.DepartureNotifications
      with patch.object(departure_alert, 'DepartureNotifications',
                        lambda: constructor(params=NoSavedSettings())):
        self.planner = self.LongitudinalPlanner(self.cp, init_v=s.speed_mps,
                                                init_a=s.accel_mps2, clock_ns=lambda: s.tick_ns)
      self.solver_observer = ObservedSolver(self.planner.mpc.solver)
      self.planner.mpc.solver = self.solver_observer
    bus, car = self._bus(s)
    self.solver_observer.last_status = None
    self.planner.update(bus, now_ns=s.tick_ns, drive_id=1)
    status = self.solver_observer.last_status
    if status is None:
      raise RuntimeError('native_solver_did_not_execute')
    if status != 0:
      raise RuntimeError(f'native_solver_status_{status}')
    target = float(self.planner.output_a_target)
    output = float(self.control.update(True, car, target,
                                       bool(self.planner.output_should_stop), self.limits))
    jerk = float(self.planner.j_desired_trajectory[0])
    follow = float(self.planner.mpc.params[0, 4])
    values = (target, output, jerk, follow)
    if not all(math.isfinite(value) for value in values):
      raise RuntimeError('nonfinite_native_output')
    return dict(status='NATIVE_CALCULATION', solver_status=status, target_accel_mps2=target,
                hypothetical_accel_mps2=output, target_jerk_mps3=jerk, follow_seconds=follow,
                should_stop=bool(self.planner.output_should_stop), fcw=bool(self.planner.fcw),
                source=str(self.planner.mpc.source), solve_seconds=float(self.planner.mpc.solve_time),
                predicted_speed_mps=float(self.planner.v_desired_trajectory[0]))


def run(samples: tuple[Sample, ...], *, native: bool) -> dict:
  if ROOT == Path('/data/openpilot') or Path('/data/openpilot') in ROOT.parents:
    raise RuntimeError('device source path is forbidden')
  check(ROOT)
  if not 0 < len(samples) <= MAX_CYCLES:
    raise ValueError('cycle count outside bounds')
  stack = NativeStack() if native else None
  rows = []
  last_tick = None
  last_stamps = None
  recovery = 0
  for s in samples:
    reason = admit(s, last_tick, last_stamps)
    if last_tick is None or s.tick_ns > last_tick:
      last_tick = s.tick_ns
    if reason is None:
      last_stamps = s.stamps.copy()
    if reason:
      recovery = 0
      if stack is not None:
        stack.reset()
      row = dict(status='VETO', reason=reason, hypothetical_accel_mps2=None,
                 solver_status=None)
    elif recovery == 0 and rows and rows[-1]['status'] == 'VETO':
      recovery = 1
      row = dict(status='VETO', reason='recovery_confirmation',
                 hypothetical_accel_mps2=None, solver_status=None)
    elif stack is None:
      recovery = 2
      row = dict(status='HOST_CONTRACT_ONLY', reason='native_not_requested',
                 hypothetical_accel_mps2=None, solver_status=None)
    else:
      recovery = 2
      try:
        row = stack.calculate(s)
      except Exception as e:
        stack.reset()
        recovery = 0
        row = dict(status='VETO', reason=f'planner_or_solver_error:{type(e).__name__}:{e}',
                   hypothetical_accel_mps2=None, solver_status=None)
    rows.append(dict(label=LABEL, name=s.name, tick_ns=s.tick_ns,
                     input_speed_mps=s.speed_mps, lead_gap_m=s.lead_m,
                     model_stop_distance_m=s.stop_distance_m, **row))
  source_sha = subprocess.run(('git', 'rev-parse', 'HEAD'), cwd=ROOT, check=True,
                              capture_output=True, text=True).stdout.strip()
  return dict(label=LABEL, source_sha=source_sha,
              base_sha='a567ef0fd00a66486ade4d555ccd1486ec9d01b3',
              mode='NATIVE' if native else 'HOST_CONTRACT_ONLY', cycles=rows,
              caveat='Synthetic inputs; no stock ACC parity or vehicle validation')


def main():
  parser = argparse.ArgumentParser(description='C22 bounded offline longitudinal calculator')
  parser.add_argument('--offline-simulation', action='store_true', required=True)
  parser.add_argument('--scenario', choices=sorted(cases()), required=True)
  parser.add_argument('--native', action='store_true')
  args = parser.parse_args()
  try:
    print(json.dumps(run(cases()[args.scenario], native=args.native), indent=2, sort_keys=True))
  except NativeUnavailable as e:
    parser.exit(2, f'NATIVE UNAVAILABLE: {e}\n')


if __name__ == '__main__':
  main()
