# Validation record

Initial reconstruction from owner development discussions and repository snapshot. This is not a new test run, and no raw captured traces or measurement logs were supplied as verification evidence for these historical hardware tests. Status must be updated only with attributable evidence.

| Area | Evidence | Status / limits |
|---|---|---|
| BME280 / I²C | Owner previously reported chip ID 0x60 at 0x76, compensated readings and logic-analyzer inspection using PulseView (register 0xF7 read, repeated START, ACK/NACK/STOP). | Historical owner-reported success; not rerun. |
| Environment service | Owner reported periodic readings alongside lighting and input tasks. | Historical owner-reported operation; no current integrated build test. |
| WS2812E / lighting | Owner previously tested RMT LED control, colors/brightness and acknowledgement; millisecond-to-tick issue corrected. | Historical owner-reported success; final load/timing and future timer interactions untested. |
| Legacy switches / system events | Owner reported switch input and lighting acknowledgement tests. | Historical limited functionality; current startup state and actual privacy enforcement not validated. |
| I²S / audio | Source shows bus functions and allocation; prior build artifacts exist. | Actual microphone capture/format and continuous audio service unconfirmed. |
| Full baseline | Not implemented. | No end-to-end validation, memory or timing measurement. |

The archive includes prior build records and all feature/test flags are disabled in its current configuration. Build artifacts do not establish execution of disabled paths. No fresh build, flash, attached-device operation or physical measurement was performed during this documentation creation.

## Recording future evidence

For each approved check record date, feature/commit, exact config, verification method, expected behavior, actual result, status (pass/fail/not run), evidence location if available, and limitations. Distinguish agent-run software checks from owner hardware results. Do not record secrets or personal audio. See [verification plan](verification-plan.md).
