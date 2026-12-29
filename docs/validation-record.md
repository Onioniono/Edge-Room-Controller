# Validation record

Owner-reported bench results and inspection of [primary firmware](../src/esp32/components/INDEX.md) at `4a94cce`. No build, simulation, flash or hardware test was run during this documentation update.

| Area               | Historical evidence                                                                                                                | Limits                                                                                |
| ------------------ | ---------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------- |
| BME280 / I2C       | Chip ID 0x60 at 0x76, compensated readings and PulseView logic-analyzer inspection (register 0xF7, repeated START, ACK/NACK/STOP). | Owner-reported success; not rerun.                                                    |
| Environment        | Periodic readings alongside lighting.                                                                                              | Owner-reported operation; conditional acquisition and current integration not tested. |
| WS2812E / lighting | RMT LED output, colors, brightness and acknowledgement; ms-to-tick issue corrected.                                                | Owner-reported success; final electrical load/timing and timer behavior untested.     |
| Manager startup    | Owner reports successful operation with the current dependency set.                                                                | No separate startup trace supplied.                                                   |
| INMP441 audio      | Owner observed changing signed PCM levels and enable/mute messages.                                                                | n/a                                                                                   |
| Full baseline      | Partial implementation.                                                                                                            | No integrated memory, timing, stability or hardware acceptance result.                |

The display and encoder have no recorded physical validation.

## Audio bench evidence

The owner supplied nine one-second serial windows from ambient noise, finger snaps and clapping before the [test relocation](../src/esp32/main/INDEX.md). The exact flashed revision and test date were unspecified.

- Enable at 2,191 ms. The first window contained 12,032 samples, consistent with the startup discard and block timing. The next eight alternated between 15,872 and 16,128, averaging 16,000 samples/s.
- One quiet-range window spanned -90 to +78. Two windows reached -32,768 and the highest positive value was +31,849. The negative limit suggests possible clipping. Extrema alone cannot establish its cause or duration.
- The excerpt ends with mute at 12,141 ms. It does not establish post-mute clock shutdown, queue clearing, restart, signal alignment or sustained loss-free operation.

Commit `4a94cce` records a successful audio test and contains the relocated loop. No separate post-relocation measurements were supplied.

Record future checks only with attributable evidence: date/revision, relevant configuration, method, expected and observed result, pass/fail/not run, evidence location and limitations. Distinguish static inspection, compilation, executed software tests and owner physical validation. Feature-specific acceptance criteria come from approved requirements and contracts; include relevant regression, error/state, privacy and resource checks. No secrets or personal audio.
