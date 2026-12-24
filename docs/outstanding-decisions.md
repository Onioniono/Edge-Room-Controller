# Outstanding decisions

Owner-controlled. Resolve only when the associated feature is assigned or the owner supplies a decision. No automatic research, selection, allocation or implementation.

| Area | Unresolved |
|---|---|
| Audio | INMP441 L/R wiring, sample alignment/conversion, I2S lifecycle owner, buffering and ESP-SR AFE/WakeNet/MultiNet versions/models. |
| Memory | Primary flash/PSRAM configuration, partition/model storage, reproducible configuration for each application and simultaneous resource budget. |
| Voice/timer | Vocabulary, repeated digits, valid minute range, confirmation/correction, cancellation, timeout, fallback, replacement of active timer, reminder color and competing lighting commands. |
| Privacy | Boot defaults; queued/in-flight audio and requests on disable; exact status indication and any separate network/weather controls. |
| Manual input | Ordered PEC11R-4215F-S0024; confirm physical variant, pinout, encoder attachment to primary or display, GPIO/debounce/navigation and final knob/mount. |
| Display hardware | Verify received Hosyond board revision and markings, panel, pinout, connector type/cables, backlight control, supply/current, optical performance and touch independence. Candidate Elecrow/LCDWIKI/VIEWE documentation is not yet verified as applicable. |
| Interprocessor link | UART preferred, SPI alternative; verify electrical levels and exposed pins, shared functions (including touch interrupt/audio/SD), primary allocation, protocol framing, bounds, recovery and state synchronization. |
| Mirror | Select after display tests: approximately 6 x 6 in, optical properties, material/thickness, price and whether rear PCAP compatibility remains mandatory. Integrated touch is not a baseline requirement. |
| UI | Default view, settings navigation, scrolling/paging, error/cancellation display, system metrics scope, LVGL version/integration and panel driver/configuration. |
| Networking/weather | Wi-Fi connection lifecycle and credentials, failure handling, provisional Open-Meteo provider (research when assigned), forecast fields/location configuration, cache bounds, refresh/current request behavior and network permissions. |
| Mechanical/electrical | Frame/backplate dimensions/material, perfboard/connectors, routing, final 5 V/3.3 V regulation, supply capacity, simultaneous load, insulation and strain relief. |
| Cloud | Provider/model, transcription or direct speech input, cost/quotas, TLS/authentication, request format, explicit trigger, capture endpoint, recording/response bounds, timeout/error/cancellation and credential handling. |
| Integration | Display project initialization and approved component paths, public interfaces, dependency/task ownership, resource limits and feature-specific acceptance checks. Existing primary manager still references absent legacy `input_service`; reconcile only in an approved task. |

Approved choices belong in [baseline](baseline.md), [architecture](architecture.md), [hardware](hardware/INDEX.md) or the [component index](../src/esp32/components/INDEX.md), as applicable. Update this list only on owner authorization.
