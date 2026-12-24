# Primary ESP32 firmware

Existing primary room-controller ESP-IDF C/FreeRTOS project. The [display firmware](../display/INDEX.md) has its own sibling directory and will be developed as a separate ESP-IDF project. [Components](components/INDEX.md), [application entry](main/INDEX.md) and [project CMake](CMakeLists.txt) describe source organization. [Architecture](../../docs/architecture.md) governs approved relationships.

Configuration: ESP-IDF v5.5.1 referenced by editor settings, target `esp32s3`, 2 MB configured flash, PSRAM disabled, 100 Hz FreeRTOS tick. Hardware is documented N8R8 (8 MB flash/8 MB PSRAM). Verify live configuration and actual board before memory/model integration. Archive editor settings contain an obsolete pre-rename path; owner controls editor/toolchain setup.

Use existing installed tools only under [agent rules](../../AGENTS.md). `sdkconfig`, build outputs, managed dependencies and local IDE settings are governed by ignore rules; do not index generated artifacts. No Docker requirement implied by an existing devcontainer. No toolchain or configuration change authorized by this document.
