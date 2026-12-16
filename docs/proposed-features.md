# Inactive proposed features

Not baseline requirements. No research, dependencies, interfaces, placeholders, GPIO reservations or mechanical provisions solely for these items. Promotion requires explicit owner approval and revised active requirements.

| Possibility | Scope |
|---|---|
| Secondary controller | Optional Raspberry Pi 5 or other SBC for computational offload, advanced local speech/LLM and selectable operating modes. ESP32 remains standalone-capable and hardware authority; cloud disable need not disable independent local computation. |
| Secondary LCD | Separate larger display; ESP32 display may show status/instrumentation when SBC is active. |
| UI alternatives | Advanced UI, gesture, touchscreen or removable magnetic rotary experiment. |
| Power management | Actual power measurement, graceful shutdown, persistent settings and possible secondary power gating. |
| Timer expansion | Multiple timers, snooze or more natural unrestricted duration parsing. |
| Cloud expansion | Multiple providers/models. |
| Wireless Minecraft lantern | Separate wireless MCU drives WS2812E lighting under main controller lighting authority. Spare ESP32/compatible board and ESP-NOW are candidates; own supply, protocol and coexistence with cloud Wi-Fi remain unselected. |

No audio output is planned. No custom PCB. See [baseline](baseline.md).
