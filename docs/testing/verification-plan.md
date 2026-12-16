# Verification plan

This is a planning checklist of intended acceptance checks, not an instruction to run all tests now or evidence they have passed. Tailor to the approved feature. No new test files or hardware actions by agents without authorization; the owner performs physical validation.

| Feature | Software review / authorized checks | Owner hardware / integrated checks |
|---|---|---|
| I²C / environment | Error paths, units, latest-value contract, build with relevant flags | Valid readings and bus transactions |
| Lighting | Base/override transitions, queue behavior, range checks, expiry/dismissal | Colors, brightness, persistent reminder and acknowledgement restoration |
| I²S / audio | Init/cleanup, sizes, returned bytes, conversion, mute and memory ownership | Actual clocks/channel/sample format and useful voice samples |
| ESP-SR | Model/config compatibility, valid command mapping and state transitions | Wake word, local commands, noise/repeated digits and recognition reliability |
| Timer | Valid/invalid duration, digit session, one expiration, independent operation | Offline manual and voice setup, reminder persists until explicit dismissal |
| Manual UI | Rotation/press event handling, debouncing, view/menu state | Physical detents, press reliability, navigation and ability to reenable mic manually |
| Privacy | Mic manual-only enable, manual/voice disable; cloud gating and pending-work behavior | No voice reenable, local-only operation when cloud off, no unauthorized audio flow |
| Display | Static view transitions, text size bounds, no auto-return | Visibility through mirror, navigation, explicit return from cloud answer |
| Cloud | Request permission, timeout/error/size handling, TLS/auth and no sensitive logs | Owner-authorized real request, readable response, offline degradation |
| Integrated baseline | Build/dependency review, task/resource measurement plan | Simultaneous workloads, heap/PSRAM, stack margin, stability and safe electrical assembly |

Report commands actually run, results and untested areas. Inspect feature flags and linked paths; a successful build alone does not validate a functional subsystem. Never fabricate observations or automatically fetch dependencies. See [validation record](validation-record.md) and [verification role](../../agents/roles/verification.md).
