# System architecture

Baseline design boundaries. Names of unimplemented responsibilities below are conceptual, not approved component paths, APIs or task allocations. See [actual primary components and contracts](../src/esp32/components/INDEX.md) and [source organization](../src/INDEX.md).

## Logical relationships

```text
PRIMARY ESP32-S3 (room controller)
  Encoder (connection TBD) / INMP441 -> manual input / local SR
                                     -> command routing / system policy
                                        |--> lighting -> WS2812 driver
                                        |--> timer -> lighting reminder
                                        |--> mic and cloud permission state
                                        +--> explicit question -> cloud AI
  BME280 -> I2C / sensor driver -> environment data
  Wi-Fi connection management -> weather service / cloud AI service
  System metrics, state, readings, forecasts, answers and UI commands
                          <--> wired interprocessor link <--> UI events
DISPLAY ESP32-S3 (independent application)
  Received data / state -> view and navigation -> LVGL -> panel driver -> LCD
  Backlight control; optional future touch input
```

Arrows show logical data flow, not CMake dependencies. Primary system manager coordinates lifecycle and shared policy; drivers handle hardware transport; services own their subsystem state. Manual and local voice actions reach the same approved behavior through command routing. The display controller owns presentation, not room-control policy. No general-purpose computation offload unless separately justified and approved.

## Application boundaries

| Responsibility | Boundary |
|---|---|
| Primary firmware | Own authoritative room state, sensing, lighting, timer, audio/recognition, privacy, network connection and remote requests. Local functions remain usable without a functioning display link or internet where applicable. |
| Display firmware | [Separate application](../src/display/INDEX.md) under `src/display/`, with independent build, configuration, entry point and flashing. Own UI layout, view navigation, text wrapping/scrolling, rendering and backlight. Presentation-specific calculations are local; forward system-changing requests to primary. No independent room-control authority. |
| Interprocessor link | Wired bidirectional application data/commands, not pixel frames. UART is preferred; SPI is an alternative pending actual board/pin verification. Define message framing, bounds, link/error handling and state synchronization before implementation. No approved protocol or GPIO assignment yet. |
| Input | Encoder A/B/switch and voice converge on approved command behavior. Encoder attachment/ownership and division of navigation events remain open; primary attachment is a candidate. Touch is inactive for baseline. |

## Primary service ownership

| Responsibility | Boundary |
|---|---|
| Environment | Acquire compensated values; expose an approved thread-safe retrieval contract, not direct display rendering. |
| Lighting | Own base mode, brightness and temporary overrides; persistent timer reminder is a base-state transition, not an indefinite task delay. |
| Audio | One approved I2S lifecycle owner; manage acquisition, buffer ownership and sample conversion; local SR dispatches configured command IDs, not unrestricted transcripts. |
| System policy | Coordinate startup, command dispatch, independent mic/cloud permissions and shared state. Enforce gates at capture and external submission; pending-work behavior requires approval. |
| Timer | Own countdown and expiry independent of the display; notify lighting through an approved contract. |
| Wi-Fi | Reusable connection lifecycle, connection state and reconnection; no weather- or AI-specific processing. Weather and cloud AI use shared connectivity rather than managing the radio independently. |
| Weather | Own forecast requests, hourly refresh, current-condition requests, parsing/cache and stale/error state. Use configured location; no LLM dependency for routine weather. |
| Cloud AI | Own explicitly authorized remote question processing, request lifecycle and bounded response handling. No automatic forwarding of local commands. |

## RTOS and data acquisition

- Retain the validated periodic `environment_service` task and add conditional measurement acquisition. Keep existing `bme280` and `i2c_bus` architectures unless a functional requirement necessitates change. Account for acquisition resumption when a view is selected.
- Internal system monitoring and additional display-dependent acquisition tasks should preferably block when inactive. Primary acquisition depends on the active view communicated by the display or another authorized operation. Shared interfaces and independent background services, including hourly weather refresh and timer, remain operational as required.
- Audio needs bounded reads and timely processing; network/link work must not starve it. Timer does not busy-wait. Convert milliseconds to ticks where required. Define synchronization, queue bounds, resource ownership and blocking before cross-component implementation; keep ISR work minimal if used.
- Select task boundaries, priority, stack, affinity and memory placement from actual requirements and measurements. Verify internal RAM, PSRAM, DMA constraints, model storage and simultaneous workload on each target. Do not assume either board is sufficient until integration is measured.
- Display application uses LVGL; `esp_lcd` RGB panel driver is preferred, with integration component/version and panel configuration subject to validation. Keep graphics and panel handling off primary. Do not assume the two boards share memory, GPIO resources or runtime state.

Actual task definitions and known limitations are in the [primary component index](../src/esp32/components/INDEX.md); physical wiring is in [hardware](hardware/INDEX.md). Public interface changes, new dependencies, task/ownership changes and new paths require approval under [AGENTS.md](../AGENTS.md).
