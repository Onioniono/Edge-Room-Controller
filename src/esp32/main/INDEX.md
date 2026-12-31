# Application entry

[main.c](main.c) calls `system_manager_init()`, `system_manager_start()` and `system_manager_test()` through `ESP_ERROR_CHECK`. [CMake](CMakeLists.txt) declares the manager dependency. The [manager](../components/system_manager/system_manager.c) coordinates startup.

## Active serial test

The [current flags](../components/system_manager/system_config.h) enable I²S, speech and lighting. Only `TEST_SPEECH_SERVICE` runs. The raw PCM test requires speech processing to be disabled because both consume the same audio queue.

1. The test waits up to 15 seconds for speech initialization. On success it stays in the serial loop with the microphone muted. Press `e` to enable or `m` to mute.
2. Say “Hey Nova” or “Hey Muse” and wait for `Listening for one command`. Each wake allows one command within six seconds. A timeout returns to wake detection.
3. Say “turn on the light” for purple or “turn off the light” for off. Check the strip visually after a queue acknowledgement. Wake again before each command.
4. “Mute the microphone” and “turn off the microphone” both stop capture. Only manual input can re-enable it. See [owner results](../../../docs/validation-record.md#esp-sr-stage-3) for verified cases.
