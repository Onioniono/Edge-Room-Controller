# Primary ESP32 firmware

Existing primary room-controller ESP-IDF C/FreeRTOS project. The [display firmware](../display/INDEX.md) has its own sibling directory and will be developed as a separate ESP-IDF project. [Components](components/INDEX.md), [application entry](main/INDEX.md) and [project CMake](CMakeLists.txt) describe source organization. [Architecture](../../docs/architecture.md) governs approved relationships.

## Local speech and command routing

Stages 1–3 are implemented. The [serial test](main/INDEX.md) exercises the INMP441, local English recognition, microphone mute and WS2812E lighting. See [component contracts](components/INDEX.md) for task ownership and [validation](../../docs/validation-record.md#esp-sr-stage-3) for observed results and coverage limits.

- The [tracked defaults](sdkconfig.defaults) target ESP32-S3 at 240 MHz with 8 MiB flash and 80 MHz octal PSRAM. The owner tested ESP-IDF v5.5.1 on N8R8 hardware with 8 MiB PSRAM. The [manifest](main/idf_component.yml) pins ESP-SR 3.0.0. See the [dependency lock](dependencies.lock).
- The [partition table](partitions.csv) preserves NVS and PHY data. The factory application starts at `0x10000` with size `0x3F0000`. The 4 MiB `model` partition runs from `0x400000` to the flash boundary at `0x800000` exclusive. There is no OTA slot.
- The speech service expects NSNet4, VADNet1 Medium, WakeNet10 `wn10_heynova` and `wn10_himuse`, English MultiNet7 `mn7_en` and `fst`. The application registers its English phrases at startup.

Archive editor settings contain an obsolete pre-rename path. The owner controls editor and toolchain setup.

Use existing installed tools only under [agent rules](../../AGENTS.md). `sdkconfig`, build outputs, managed dependencies and local IDE settings are governed by ignore rules; do not index generated artifacts. No Docker requirement implied by an existing devcontainer. No toolchain or configuration change authorized by this document.
