# Outstanding decisions

Owner-controlled. Resolve only when the associated feature is assigned or the owner supplies a decision. No automatic research, selection, allocation or implementation.

| Area | Unresolved |
|---|---|
| Audio | INMP441 L/R wiring, sample alignment/conversion, I2S lifecycle owner, buffering and ESP-SR AFE/WakeNet/MultiNet versions/models. |
| Memory | Actual flash/PSRAM configuration, partition/model storage, reproducible configuration and simultaneous resource budget. |
| Voice/timer | Vocabulary, repeated digits, valid minute range, confirmation/correction, cancellation, timeout, fallback, replacement of active timer, reminder color and competing lighting commands. |
| Privacy | Boot defaults; queued/in-flight audio and requests on disable; exact status indication. |
| Manual input | Exact encoder, knob, detent/pulse count, shaft/mount, pushbutton, electrical behavior, GPIO/debounce/navigation. Candidate listings: [PEC11R-4220K-S0024](https://www.amazon.com/dp/B00HKIMVHU), [PEC11R-4215F-S0024](https://www.amazon.com/dp/B093P29XL8); neither selected/purchased, specs unverified. |
| Mirror and LCD | Mirror/frame selection first, optical properties, LCD size/controller/interface/resolution/brightness, depth and power; verify visibility in actual room lighting. |
| UI | Default information view, settings navigation, scrolling/paging, error/cancellation display. |
| Mechanical/electrical | Support dimensions/material, perfboard/connectors, routing, supply capacity, load, insulation and strain relief. |
| Cloud | Provider/model, transcription or direct speech input, cost/quotas, TLS/authentication, request format, explicit trigger, capture endpoint, recording/response bounds, timeout/error/cancellation and credential handling. |
| Integration | Approved component paths, public interfaces, dependency/task ownership, resource limits and feature-specific acceptance checks. |

Approved choices belong in [baseline](baseline.md), [architecture](architecture.md), [hardware](hardware/INDEX.md) or the [component index](../src/esp32/components/INDEX.md), as applicable. Update this list only on owner authorization.
