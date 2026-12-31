# Validation record

Owner-reported bench results and inspection of [primary firmware](../src/esp32/components/INDEX.md). Revisions are identified below where known. No agent build, simulation, flash or hardware test was run during this documentation update.

**ESP-SR Stages 1–3 are implemented.** Source reviewed at `46af9a8` covers local speech processing, wake and voice activity detection, English command recognition and routing to lighting and microphone mute. The owner traces below cover specific bench scenarios. No clean-build reproduction or full-system acceptance run is recorded.

| Area               | Historical evidence                                                                                                                | Limits                                                                                |
| ------------------ | ---------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------- |
| BME280 / I2C       | Chip ID 0x60 at 0x76, compensated readings and PulseView logic-analyzer inspection (register 0xF7, repeated START, ACK/NACK/STOP). | Owner-reported success; not rerun.                                                    |
| Environment        | Periodic readings alongside lighting.                                                                                              | Owner-reported operation; conditional acquisition and current integration not tested. |
| WS2812E / lighting | RMT LED output, colors, brightness and acknowledgement; ms-to-tick issue corrected.                                                | Owner-reported success; final electrical load/timing and timer behavior untested.     |
| Manager startup    | Stage 3 trace shows audio, speech and lighting startup with the microphone muted.                                                    | Speech test configuration only.                                                       |
| ESP-SR Stage 1     | [Boot, model initialization, sustained processing and restart passed](#esp-sr-stage-1).                                              | Long-term stability untested.                                                         |
| ESP-SR Stage 2     | [VAD transitions and both WakeNet models passed the guided bench test](#esp-sr-stage-2).                                             | One session at about 2 ft. Accuracy and false-wake rates unmeasured.                  |
| ESP-SR Stage 3     | [Muse routed light on, light off and voice mute across two sessions](#esp-sr-stage-3).                                               | Nova routing, timeout and individual mute aliases unconfirmed.                        |
| INMP441 audio      | Owner observed changing signed PCM levels and enable/mute messages.                                                                | n/a                                                                                   |
| Full baseline      | Partial implementation.                                                                                                            | No integrated memory, timing, stability or hardware acceptance result.                |

The display and encoder have no recorded physical validation.

## Audio bench evidence

The owner supplied nine one-second serial windows from ambient noise, finger snaps and clapping before the raw audio test moved into `system_manager_test()`. The exact flashed revision and test date were unspecified.

- Enable at 2,191 ms. The first window contained 12,032 samples, consistent with the startup discard and block timing. The next eight alternated between 15,872 and 16,128, averaging 16,000 samples/s.
- One quiet-range window spanned -90 to +78. Two windows reached -32,768 and the highest positive value was +31,849. The negative limit suggests possible clipping. Extrema alone cannot establish its cause or duration.
- The excerpt ends with mute at 12,141 ms. It does not establish post-mute clock shutdown, queue clearing, restart, signal alignment or sustained loss-free operation.

Commit `4a94cce` records a successful audio test and contains the relocated loop. No separate post-relocation measurements were supplied.

## ESP-SR Stage 1

**Initialization and streaming passed.** The owner built, flashed and monitored the speech test. The third serial trace reports a 2026-12-29 build, ESP-IDF 5.5.1, `49509f9-dirty` and ELF prefix `228f6cfd2`, matching the local ELF at review time. The source review used `a90b992`. The log does not identify a clean flashed commit.

- **Boot and models.** The 240 MHz ESP32-S3 reported 8 MiB flash and passed the 8 MiB octal PSRAM startup test at 80 MHz. The [4 MiB model partition](../src/esp32/partitions.csv) loaded NSNet4, VADNet1 Medium, both WakeNet 10 models (`wn10_heynova`, `wn10_himuse`), English `mn7_en` and `fst`. MultiNet initialized and remained idle.
- **Processing.** The [speech service](../src/esp32/components/speech_service/speech_service.c) runs NSNet4 on CPU 1 before feeding the single-mic FD AFE. Two 256-sample blocks form one 512-sample frame. CPU 0 fetches mono PCM16. All 81 windows matched fed and fetched counts. Excluding the first, 1,306,624 samples over 81.66 s averaged 16,000.8/s against 16,000 expected. Peaks ranged from 13 to 5,029 across the run. Neither the earlier feed overflow nor the idle watchdog recurred.
- **Memory and mute.** Streaming free/largest bytes were 195,803/114,688 internal and 3,738,672/3,670,016 PSRAM. Boot was muted. Manual enable at 7,311 ms ended with mute acknowledged at 90,411 ms. One empty-ring warning coincided with shutdown, consistent with a pending fetch timing out after input stopped. Both ESP-DL minimization notices preceded successful WakeNet initialization.

### Switching and power follow-up

The owner supplied a separate serial excerpt and bench readings. Test date and flashed revision were unspecified.

- **Restart passed.** Two enabled intervals ended in acknowledged mutes at 50,241 and 75,981 ms. No periodic output appeared between the first mute and restart. The AFE and NSNet4 were recreated before re-enable at 68,911 ms. All 13 windows matched fed and fetched counts. Empty-ring warnings coincided with both mutes.
- **Memory recovery.** Both mutes returned identical free/largest byte counts of 239,907/114,688 internal and 5,322,196/5,111,808 PSRAM. No progressive loss was visible across those two snapshots.
- **Bench power.** The owner observed approximately 5.05 V in both states, about 70 mA muted and 100 mA enabled, with negligible observed ripple. Estimated input power was about 0.35 W muted and 0.51 W enabled. These readings cover the tested setup. Individual microphone consumption and peak supply requirements were not measured.
- **Limits.** Physical I²S clock shutdown, long-term memory stability, stack margins and combined workloads remain unverified. The latest-block queue can overwrite unread PCM before feed. Matching counters cannot prove lossless capture, suppression quality, wake-word accuracy or VAD behavior.

## ESP-SR Stage 2

**Guided detection passed.** The owner spoke toward the microphone at conversational volume from about 2 ft (0.6 m), approximately following the Stage 2 prompts. The serial trace reports ESP-IDF 5.5.1, a 2026-12-30 application build, `7b1f2d7-dirty` and ELF prefix `adb774cd8`, matching the local ELF at review time. Source reviewed at `c8b1b44`.

- Quiet produced silence. Ordinary speech produced speech then silence without a wake. “Hey Nova” triggered model 1 and “Hey Muse” triggered model 2 once each. The [speech service](../src/esp32/components/speech_service/speech_service.c) counted no extra wake for channel verification.
- The owner also tried “Hi Muse” after the guided sequence. The second Muse hit is consistent with that attempt. The model reports the same identifier for both greetings. The final two speech intervals had no wake, consistent with the owner's bare-name tests. Session totals were six speech starts, one Nova wake and two Muse wakes.
- Fed and fetched counts matched in all 32 windows. Excluding startup, 504,320 samples in 31.52 s averaged 16,000/s. No overflow, watchdog or fault mute appeared. The empty-ring warning coincided with shutdown. Mute was acknowledged at 37,632 ms.
- This session did not measure accuracy across speakers, distance or noise, long-run stability, or Stage 2 counter reset after re-enable. MultiNet remained idle. Command recognition and routing were outside the test.

## ESP-SR Stage 3

**Observed command paths passed.** The owner reported that tested functions behaved as intended. The supplied serial trace identifies ESP-IDF 5.5.1, application build 2026-12-30, `710be03-dirty` and ELF prefix `aa4a01372`. The exact source revision and test date are unconfirmed.

- The system started muted. English MultiNet registered four phrases. All four Muse wakes opened six-second windows and each yielded one [routed command](../src/esp32/components/command_router/command_router.c). The first session produced light on (ID 2), light off (ID 3) and microphone mute (ID 1). The lighting service received set-mode and off requests. Physical LED behavior rests on owner observation.
- Voice mute was acknowledged at 43,597 ms. No streaming or recognition output appeared before manual re-enable at 67,107 ms. A fresh Muse wake led to another ID 1 and acknowledged mute at 71,657 ms. Session totals reset from seven speech starts and three Muse wakes to one of each.
- All 40 reported windows matched fed and fetched counts. No overflow, watchdog or fault mute appeared. Empty-ring warnings coincided with shutdown. Both muted snapshots showed 231,047 internal bytes free. Free PSRAM differed by four bytes, but its largest block fell from 5,111,808 to 4,128,768 bytes. Two snapshots cannot establish a trend.
- Both mute phrases share ID 1. The trace cannot distinguish them. It shows speech without dispatch before the first wake, but the spoken input is unknown. Nova command routing, timeout, manual cancellation during listening, deliberate attempts while muted and long-run reliability remain unverified.

## Recording checks

Record future checks only with attributable evidence: date/revision, relevant configuration, method, expected and observed result, pass/fail/not run, evidence location and limitations. Distinguish static inspection, compilation, executed software tests and owner physical validation. Feature-specific acceptance criteria come from approved requirements and contracts; include relevant regression, error/state, privacy and resource checks. No secrets or personal audio.
