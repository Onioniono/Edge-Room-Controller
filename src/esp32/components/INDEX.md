# Existing firmware components

Navigation for existing ESP32 firmware components. Public headers define available interfaces, source files contain their implementations, and CMakeLists.txt files establish component registration and build dependencies.

See [current contracts](../../../docs/interfaces/current-contracts.md) and [component responsibilities](../../../docs/architecture/component-responsibilities.md) for additional context.

## Audio Service

Microphone acquisition and audio processing. Currently partially implemented.

- [audio_service.h](audio_service/include/audio_service.h)
- [audio_service.c](audio_service/audio_service.c)
- [CMakeLists.txt](audio_service/CMakeLists.txt)

## BME280

Environmental sensor driver responsible for initialization, measurement acquisition and compensation.

- [bme280.h](bme280/include/bme280.h)
- [bme280.c](bme280/bme280.c)
- [CMakeLists.txt](bme280/CMakeLists.txt)

## Command Router

Existing empty local directory intended for command routing. Not implemented.

## Environment Service

Periodic acquisition and handling of environmental measurements.

- [environment_service.h](environment_service/include/environment_service.h)
- [environment_service.c](environment_service/environment_service.c)
- [CMakeLists.txt](environment_service/CMakeLists.txt)

## Hardware Configuration

Centralized hardware and GPIO assignments.

- [hardware_config.h](hardware_config/include/hardware_config.h)
- [CMakeLists.txt](hardware_config/CMakeLists.txt)

## I2C Bus

I2C bus initialization, management and access.

- [i2c_bus.h](i2c_bus/include/i2c_bus.h)
- [i2c_bus.c](i2c_bus/i2c_bus.c)
- [CMakeLists.txt](i2c_bus/CMakeLists.txt)

## I2S Bus

I2S receive-channel initialization, deinitialization and audio acquisition.

- [i2s_bus.h](i2s_bus/include/i2s_bus.h)
- [i2s_bus.c](i2s_bus/i2s_bus.c)
- [CMakeLists.txt](i2s_bus/CMakeLists.txt)

## Input Service

Legacy physical switch polling and input-event reporting. The directory has since been deleted. Obsolete source will subsequently remain accessible through Git history.

## Lighting Service

Queue-driven lighting control, operating states, brightness and temporary overrides.

- [lighting_service.h](lighting_service/include/lighting_service.h)
- [lighting_service.c](lighting_service/lighting_service.c)
- [CMakeLists.txt](lighting_service/CMakeLists.txt)

## System Manager

System initialization, service coordination, event handling and system-wide state management.

- [system_manager.h](system_manager/include/system_manager.h)
- [system_manager.c](system_manager/system_manager.c)
- [system_config.h](system_manager/system_config.h)
- [CMakeLists.txt](system_manager/CMakeLists.txt)

## WS2812

RMT-based LED strip driver responsible for pixel data and physical lighting output.

- [ws2812.h](ws2812/include/ws2812.h)
- [ws2812.c](ws2812/ws2812.c)
- [CMakeLists.txt](ws2812/CMakeLists.txt)

## Development boundaries

Existing source files and public headers establish the current implementation. Consult approved requirements and interface contracts before modifying component behavior or dependencies.

New components, files and directories require owner approval. Do not create speculative infrastructure for inactive features.