# Current development status

Snapshot basis: supplied Edge-Room-Controller ZIP; `baseline` and recorded `origin/baseline` both point to `6a2492912944896e681ce2c86a56e1ebd96604f1` (Setup audio service initialization, October 24, 2026). No remote fetch, new build or hardware verification was performed during documentation preparation. Owner-reported prior tests are recorded in [validation](../testing/validation-record.md). Recheck live working tree before acting.

| Component | Observed progress | Remaining work / limitations |
|---|---|---|
| hardware_config | GPIO4–11 definitions | Retire switch assignments and select new pins only in approved tasks. |
| i2c_bus | Bus initialization/handle and private scan helper | Scan helper is present, not called by active init. |
| bme280 | Register access, calibration, measurement and compensation | Previously tested; conditional manager test uses wrong temperature field. |
| environment_service | Periodic 30 s acquisition/logging | No public latest-reading getter for UI. |
| ws2812 | RMT, 60-pixel GRB buffer, show/clear | Previously tested; verify timing and power with actual strip when needed. |
| lighting_service | Queue, static modes, brightness, base/override and timed acknowledgement | Timer reminder absent; temporary delay blocks queue, interactions need design. |
| input_service | Active-low switch polling and change events | Legacy; initial state not sent, declared getters lack definitions, mute log meaning inconsistent with manager; replace only in approved task. |
| system_manager | Lifecycle calls, event queue and mic/cloud bool updates | No effective privacy enforcement, audio integration incomplete, error events not handled. |
| i2s_bus | RX initialization, deinit and read | Hardware validation unconfirmed; partial init/cleanup and ownership need review. |
| audio_service | I²S init plus 2048-byte raw allocation | Start/stop/mute stubs; no acquisition task or conversion/processing. |
| command_router | Empty local directory | No code. |
| ESP-SR, timer, manual rotary UI, LCD, Wi-Fi/cloud | Not implemented | Baseline work, not speculative components. |

## Configuration and build observations

- ESP-IDF v5.5.1 is referenced by snapshot VS Code configuration; target `esp32s3`. `sdkconfig` specifies 2 MB flash, PSRAM disabled, FreeRTOS 100 Hz. Board is documented N8R8 (8 MB each). Verify actual hardware and configure appropriate memory/partitions before speech/display integration; no configuration has been changed.
- All feature and test macros in [system_config.h](../../src/esp32/components/system_manager/system_config.h) are zero. `app_main` calls manager init, start and test; successful build with flags off does not validate subsystems. Archive includes prior build outputs/logs; no fresh build result is claimed.
- Manager conditionally calls `i2s_bus_init()` but its CMake dependencies and includes omit I²S; audio init also calls I²S init. Enabling and integrating audio requires one lifecycle owner and correct dependencies. Existing I²S initialization does not fully clean up all failure paths.
- BME280 conditional test uses `temperature_c`, whereas current public structure has `temperature_f`. Review before enabling test. `input_gpio_init()` logs configuration errors but returns success; current system mic state is a software bool, not a functioning mute control.
- VS Code configuration contains an obsolete pre-rename build path. Owner should verify editor/toolchain configuration. Do not expose personal absolute paths or modify system settings.

## Next development focus

Resume audio acquisition and conversion from existing initialization, not from scratch, subject to owner-approved plan. Correct necessary startup and configuration issues within the approved scope. See [RTOS snapshot](../architecture/rtos-architecture.md) and [current contracts](../interfaces/current-contracts.md). No code has been modified as part of this documentation reset.
