# Primary ESP32-S3 pin map

The current firmware source of truth is [hardware_config.h](../../src/esp32/components/hardware_config/include/hardware_config.h). This snapshot records actual definitions, not a new allocation.

| GPIO | Current symbol    | Direction     | Connection                 |
| ---: | ----------------- | ------------- | -------------------------- |
|    4 | I2S_BCLK_GPIO     | Out           | INMP441 BCLK/SCK           |
|    5 | I2S_WS_GPIO       | Out           | INMP441 WS                 |
|    6 | I2S_SD_GPIO       | In            | INMP441 SD                 |
|    7 | LED_DATA_GPIO     | Out           | SN74AHCT125 -> WS2812E DIN |
|    8 | I2C_SDA_GPIO      | Bidirectional | BME280 SDA                 |
|    9 | I2C_SCL_GPIO      | I²C clock     | BME280 SCL                 |
|   10 | MIC_MUTE_GPIO     | In            | Legacy active-low switch   |
|   11 | CLOUD_ENABLE_GPIO | In            | Legacy active-low switch   |

GPIO10/11 are not free merely because switch retirement is planned. Remove the old implementation and approve new allocation first.

## Board constraints to verify before new assignments

Earlier hardware notes identified GPIO19/20 for native USB, GPIO43/44 for UART0 programming/debugging, GPIO0/3/45/46 as strapping-related, GPIO35–37 as used by the N8R8 octal memory configuration, and GPIO38 as the onboard RGB LED on a DevKitC-1 revision. Confirm exact board revision and manufacturer documentation before relying on these notes. Preserve development interfaces and avoid conflicts with memory/strapping. No baseline reservation of GPIO17/18 for Pi UART; the earlier Pi reservation is retired, not a blanket declaration of availability.

No encoder or interprocessor-link pins have been assigned on the primary. The Hosyond has a separate GPIO namespace; its connector and panel assignments are not verified. Do not copy candidate board pin tables or reserve pins solely for inactive features. Check electrical capabilities, boot states, pin multiplexing, actual wiring and the chosen module before approval. Update this map with the header only through approved changes.
