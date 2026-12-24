# Display firmware

Separate ESP-IDF application for the Hosyond ESP32-S3 display board. The `src/display/` directory exists; the firmware project has not been initialized. No application source, build configuration, components, drivers or tests are implemented here yet.

- Intended responsibilities: UI layout and navigation, text presentation, LVGL rendering and backlight control. Room-control policy and authoritative system state belong to the [primary firmware](../esp32/INDEX.md).
- LVGL is selected; `esp_lcd` RGB panel driver is preferred pending hardware verification. Wired application-data communication is required; UART is preferred and SPI remains an alternative. No protocol or GPIO allocation is finalized.
- Integrated touch is not required for baseline operation. No independent network connection or general-purpose computation offload is planned for the display application.

See [architecture](../../docs/architecture.md), [baseline](../../docs/baseline.md), [outstanding decisions](../../docs/outstanding-decisions.md) and [agent instructions](../../AGENTS.md). Creating the firmware project, source files, dependencies or subdirectories requires explicit owner approval. This index does not authorize implementation.
