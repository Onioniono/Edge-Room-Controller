# Validation record

Historical owner-reported results reconstructed from earlier development discussions; no raw traces supplied or tests rerun during this documentation revision. Archived source revision: `6a24929` (Setup audio service initialization, October 24, 2026). See [current component snapshot](../src/esp32/components/INDEX.md).

| Area | Historical evidence | Limits |
|---|---|---|
| BME280 / I2C | Chip ID 0x60 at 0x76, compensated readings and PulseView logic-analyzer inspection (register 0xF7, repeated START, ACK/NACK/STOP). | Owner-reported success; not rerun. |
| Environment | Periodic readings alongside lighting/input tasks. | Owner-reported operation; conditional acquisition and current integration not tested. |
| WS2812E / lighting | RMT LED output, colors, brightness and acknowledgement; ms-to-tick issue corrected. | Owner-reported success; final electrical load/timing and timer behavior untested. |
| Legacy input / events | Switch and lighting acknowledgement tests. | Limited functionality; startup state and privacy enforcement unvalidated. |
| I2S / audio | Archived bus/init code and earlier build artifacts. | Physical capture, conversion and continuous processing unconfirmed. |
| Full baseline | Not implemented in archive. | No integrated memory, timing, stability or hardware acceptance result. |

All archived feature/test flags are disabled; prior build artifacts do not establish execution of disabled code. No fresh compile, simulation, flash or measurement is claimed. The ordered display and encoder have not yet been physically validated.

Record future checks only with attributable evidence: date/revision, relevant configuration, method, expected and observed result, pass/fail/not run, evidence location and limitations. Distinguish static inspection, compilation, executed software tests and owner physical validation. Feature-specific acceptance criteria come from approved requirements and contracts; include relevant regression, error/state, privacy and resource checks. No secrets or personal audio.
