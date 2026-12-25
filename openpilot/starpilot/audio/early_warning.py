"""Tell the driver about slow traffic ahead before the camera is sure of it; never changes control authority.

early_slowing.py decides when, in plannerd; selfdrived shows it. It travels in starpilotLongitudinalPlan's
departureAlertKind/MonoTime, which only carry kinds 1 and 2 at a standstill, and whose readers ignore other kinds.
"""
KIND = 3
ALERT_TYPE = "earlySlowTraffic/warning"
EVENT_TYPE = "earlySlowTraffic"
SHOW_NS = 3_000_000_000
MAX_AGE_NS = 250_000_000
SERVICE = 'starpilotLongitudinalPlan'


class EarlyWarningSource:
  """plannerd: turns the start of a warning into (kind, model time) for SHOW_NS."""
  def __init__(self):
    self.warning = False
    self.since_ns = 0

  def sample(self, warning: bool, model_ns: int) -> tuple[int, int]:
    if warning and not self.warning:
      self.since_ns = model_ns
    self.warning = warning
    if not self.since_ns or not 0 <= model_ns - self.since_ns < SHOW_NS:
      self.since_ns = 0
      return 0, 0
    return KIND, self.since_ns


class EarlyWarningDelivery:
  """selfdrived: one chime and text for each warning, gone once the driver acts."""
  def __init__(self):
    self.done_ns = 0

  def sample(self, sm, CS, *, enabled: bool, now_ns: int):
    try:
      if not sm.all_checks([SERVICE]):
        return None
      plan = sm[SERVICE]
      kind, since_ns, stamp = int(plan.departureAlertKind), int(plan.departureAlertMonoTime), int(sm.logMonoTime[SERVICE])
    except (AttributeError, KeyError, TypeError, ValueError):
      return None
    if kind != KIND or since_ns <= self.done_ns:
      return None
    if not enabled or CS.gasPressed or CS.brakePressed:
      # The driver has it; releasing the pedal must not bring this one back.
      self.done_ns = since_ns
      return None
    if not (0 < since_ns <= now_ns and now_ns - since_ns < SHOW_NS and 0 <= now_ns - stamp < MAX_AGE_NS):
      return None
    from openpilot.selfdrive.selfdrived.events import Alert, AlertSize, AlertStatus, AudibleAlert, Priority, VisualAlert
    # MID: above notices, below the collision warning and every request to take over.
    alert = Alert("Slow Traffic", "Be ready to brake", AlertStatus.userPrompt, AlertSize.mid,
                  Priority.MID, VisualAlert.none, AudibleAlert.prompt, 0.)
    alert.alert_type, alert.event_type = ALERT_TYPE, EVENT_TYPE
    return alert
