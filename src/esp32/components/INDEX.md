# Primary firmware components and contracts

Read live headers, implementations, and CMake declarations before editing. Responsibilities below express design boundaries; current contracts/status are observations, not proof of functionality. [System architecture](../../../docs/architecture.md) defines cross-component policy; [hardware map](../../../docs/hardware/pin-map.md) defines physical relationships.

## Component registry

| Component           | Source                                                                                                                                                                    | Responsibility                                                 | Declared project dependencies                                                 |
| ------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | -------------------------------------------------------------- | ----------------------------------------------------------------------------- |
| hardware_config     | [header](hardware_config/include/hardware_config.h), [CMake](hardware_config/CMakeLists.txt)                                                                              | Central implemented GPIO assignments                           | —                                                                             |
| i2c_bus             | [header](i2c_bus/include/i2c_bus.h), [C](i2c_bus/i2c_bus.c), [CMake](i2c_bus/CMakeLists.txt)                                                                              | I2C lifecycle and shared handle                                | hardware_config                                                               |
| bme280              | [header](bme280/include/bme280.h), [C](bme280/bme280.c), [CMake](bme280/CMakeLists.txt)                                                                                   | Registers, calibration and compensation                        | i2c_bus                                                                       |
| environment_service | [header](environment_service/include/environment_service.h), [C](environment_service/environment_service.c), [CMake](environment_service/CMakeLists.txt)                  | Sensor acquisition, not rendering                              | bme280                                                                        |
| ws2812              | [header](ws2812/include/ws2812.h), [C](ws2812/ws2812.c), [CMake](ws2812/CMakeLists.txt)                                                                                   | RMT transport and pixel output, not lighting policy            | hardware_config                                                               |
| lighting_service    | [header](lighting_service/include/lighting_service.h), [C](lighting_service/lighting_service.c), [CMake](lighting_service/CMakeLists.txt)                                 | Base lighting state, brightness and overrides                  | ws2812                                                                        |
| i2s_bus             | [header](i2s_bus/include/i2s_bus.h), [C](i2s_bus/i2s_bus.c), [CMake](i2s_bus/CMakeLists.txt)                                                                              | I2S RX lifecycle and byte reads                                | hardware_config                                                               |
| inmp441 | [header](inmp441/include/inmp441.h), [C](inmp441/inmp441.c), [CMake](inmp441/CMakeLists.txt) | Microphone format, startup and block validation | i2s_bus |
| audio_service | [header](audio_service/include/audio_service.h), [C](audio_service/audio_service.c), [CMake](audio_service/CMakeLists.txt) | Acquisition lifecycle, PCM conversion and buffering | inmp441 |
| system_manager      | [header](system_manager/include/system_manager.h), [C](system_manager/system_manager.c), [config](system_manager/system_config.h), [CMake](system_manager/CMakeLists.txt) | Startup, events and shared policy                              | i2c_bus, bme280, environment_service, ws2812, lighting_service, audio_service |

Declared dependencies exclude framework drivers. Command routing, ESP-SR, timer, rotary input, interprocessor link, Wi-Fi, weather and cloud are unimplemented. The display firmware is a separate application.

## Existing contracts and implementation limits

| Interface           | Current declaration/behavior and limits                                                                                                                                                                                                                                                                                                                                               |
| ------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| i2c_bus             | `i2c_bus_init()`, `i2c_bus_get_handle()`; shared initialized handle; private scan helper not called by active init.                                                                                                                                                                                                                                                                   |
| bme280              | `bme280_init()`, `bme280_read(bme280_data_t *data)`; `temperature_f`, `pressure_hpa`, `humidity_percent`; 0x76, 100 kHz; manager conditional test uses wrong field `temperature_c`.                                                                                                                                                                                                   |
| environment_service | `environment_service_start()`; periodic logs, no latest-value getter; retain periodic architecture with approved conditional acquisition.                                                                                                                                                                                                                                             |
| ws2812              | `ws2812_init()`, `ws2812_set_pixel(index, red, green, blue)`, `ws2812_set_all(red, green, blue)`, `ws2812_clear()`, `ws2812_show()`; RGB uint8_t, zero-based uint16_t index, 60 pixels GRB, separate transmit.                                                                                                                                                                        |
| lighting_service    | Start, mode/color/brightness, override begin/end, off, temporary override. RGB uint8_t; percent brightness (default 50%), duration ms. Queue send timeout 100 ms; enqueue success is not completion. Modes off/idle/listening/processing/muted/error/acknowledgement/custom. Temporary override blocks queue consumption during delay then restores base mode; timer reminder absent. |
| i2s_bus | `i2s_bus_init(sample_rate_hz, dma_frames)` prepares Philips master RX with two 32-bit slots. Enable/disable control RX separately from deinit. Reads use caller storage, byte counts and a timeout in ms. |
| inmp441 | 16 kHz, left slot (L/R low). Rejects short reads and discards 4,096 frames (256 ms) after each enable. |
| audio_service | Init and start leave RX muted. `audio_service_set_mute(bool)` waits for the worker. Successful mute disables RX and clears pending service data. Stop retains resources for restart. `audio_service_read(block, timeout_ms)` copies the latest 256 signed mono PCM16 samples. New blocks overwrite unread data. |
| system_manager | Initializes and starts audio through the service. `system_manager_send_event(type, state)` queues mic mute or cloud state changes. The manager updates mute state after service success. The [serial test](../main/INDEX.md) runs in `system_manager_test()`. |

## Existing RTOS definitions

| Task                | Stack bytes | Priority | Trigger                           |
| ------------------- | ----------: | -------: | --------------------------------- |
| environment_task    |        4096 |        5 | Delay 30,000 ms after acquisition |
| lighting_task       |        4096 |        5 | Queue, 8 entries                  |
| system_manager_task |        3072 |        3 | Queue, 8 entries                  |
| audio_service_task | 4096 | 6 | Control notifications while muted, 50 ms RX timeout while enabled |

Audio uses four 2,048-byte DMA buffers and one 2,048-byte raw buffer. Each 16 ms block supplies 256 frames. The service takes the upper 16 bits of each left-aligned 24-bit sample and restores the signed value. A short or failed read triggers a shutdown attempt and error log.

See [active flags](system_manager/system_config.h) and [validation results](../../../docs/validation-record.md).
