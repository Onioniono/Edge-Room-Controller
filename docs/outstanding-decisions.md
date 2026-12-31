# Outstanding decisions

Owner-controlled. Resolve only when the associated feature is assigned or the owner supplies a decision. No automatic research, selection, allocation or implementation.

| Area | Unresolved |
|---|---|
| Audio | Physical L/R confirmation and measured sample alignment remain open. The [primary firmware](../src/esp32/INDEX.md#local-speech-and-command-routing) records the implemented ESP-SR version and models. |
| Memory | Reproducibility for each application and resource margins under simultaneous loads remain open. Primary flash, PSRAM and model storage are configured. See [bench limits](validation-record.md#esp-sr-stage-3). |
| Voice/timer | Timer vocabulary, repeated digits, minute range, confirmation/correction, cancellation, timeout, fallback, timer replacement, reminder color and competing lighting requests remain open. The [current phrases and window](../src/esp32/main/INDEX.md#active-serial-test) cover lighting and microphone mute. |
| Privacy | Final boot defaults, status indication, pending capture and external request handling on disable, and separate network/weather controls remain open. The [local speech implementation](../src/esp32/components/INDEX.md#speech-processing) starts muted and clears pending recognition on successful mute. |
| Manual input | Ordered PEC11R-4215F-S0024; confirm physical variant, pinout, encoder attachment to primary or display, GPIO/debounce/navigation and final knob/mount. |
| Display hardware | Verify received Hosyond board revision and markings, panel, pinout, connector type/cables, backlight control, supply/current, optical performance and touch independence. Candidate Elecrow/LCDWIKI/VIEWE documentation is not yet verified as applicable. |
| Interprocessor link | UART preferred, SPI alternative; verify electrical levels and exposed pins, shared functions (including touch interrupt/audio/SD), primary allocation, protocol framing, bounds, recovery and state synchronization. |
| Mirror | Select after display tests: approximately 6 x 6 in, optical properties, material/thickness, price and whether rear PCAP compatibility remains mandatory. Integrated touch is not a baseline requirement. |
| UI | Default view, settings navigation, scrolling/paging, error/cancellation display, system metrics scope, LVGL version/integration and panel driver/configuration. |
| Networking/weather | Wi-Fi connection lifecycle and credentials, failure handling, provisional Open-Meteo provider (research when assigned), forecast fields/location configuration, cache bounds, refresh/current request behavior and network permissions. |
| Mechanical/electrical | Frame/backplate dimensions/material, perfboard/connectors, routing, final 5 V/3.3 V regulation, supply capacity, simultaneous load, insulation and strain relief. |
| Cloud | Provider/model, transcription or direct speech input, cost/quotas, TLS/authentication, request format, explicit trigger, capture endpoint, recording/response bounds, timeout/error/cancellation and credential handling. |
| Integration | Display project initialization and approved component paths, public interfaces, dependency/task ownership, resource limits and feature-specific acceptance checks. |

Approved choices belong in [baseline](baseline.md), [architecture](architecture.md), [hardware](hardware/INDEX.md) or the [component index](../src/esp32/components/INDEX.md), as applicable. Update this list only on owner authorization.
