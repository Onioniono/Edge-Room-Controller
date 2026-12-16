# System architecture

Baseline design boundaries. Names of unimplemented responsibilities below are conceptual, not approved component paths, APIs or task allocations. See [actual components and contracts](../src/esp32/components/INDEX.md).

## Logical relationships

```text
Manual knob ------> Manual input ----+
INMP441 -> I2S -> Audio -> Local SR ---+--> Command routing / system policy
                                            |--> Lighting service -> WS2812 driver
                                            |--> Timer state -> lighting reminder
                                            |--> View / settings state -> LCD
                                            |--> Mic and cloud permission state
                                            +--> Explicit question path -> remote AI
                                                                          |
BME280 -> I2C / sensor driver -> Environment data ------------------------> View
Internal system metrics -------------------------------------------------> View
Remote answer -----------------------------------------------------------> View
```

The sensor driver depends on I2C, not the reverse; arrows above show logical data flow, not CMake dependencies. The system manager coordinates lifecycle and shared policy; drivers handle hardware transport; services own their subsystem state. Manual and local voice actions reach the same approved behavior through command routing. Do not move policy into hardware drivers or make services independently own conflicting global state.

## Ownership and constraints

| Responsibility | Boundary |
|---|---|
| Environment | Acquire compensated values; expose an approved thread-safe retrieval contract, not direct display rendering. |
| Lighting | Own base mode, brightness and temporary overrides; persistent timer reminder is a base-state transition, not an indefinite task delay. |
| Audio | One approved I2S lifecycle owner; manage acquisition, buffer ownership and sample conversion; local SR dispatches configured command IDs, not unrestricted transcripts. |
| System policy | Coordinate startup, command dispatch, independent mic/cloud permissions and shared state. Enforce gates at capture and external submission; pending-work behavior requires approval. |
| Timer | Own countdown and expiry independent of the display; notify lighting through an approved contract. |
| Display | Own view/navigation and text presentation; acquire only necessary view-dependent data. Cloud answer persists until explicit dismissal. |
| Networking | Explicit permitted remote question path; network failure must not disable local control. Bound capture, response storage, timeouts and error handling in approved design. |

## RTOS and data acquisition

- Retain the validated periodic `environment_service` task and add conditional measurement acquisition. Keep existing `bme280` and `i2c_bus` architectures unless a functional requirement necessitates change. Account for acquisition resumption when a view is selected.
- Internal system monitoring and additional display-dependent acquisition tasks should preferably block when inactive. Acquisition resumes for the active view or another authorized operation. Shared interfaces and independent background services remain operational as required.
- Audio needs bounded reads and timely processing; network/UI work must not starve it. Timer does not busy-wait. Convert milliseconds to ticks where required. Define synchronization, queue bounds, resource ownership and blocking before cross-component implementation; keep ISR work minimal if used.
- Select task boundaries, priority, stack, affinity and memory placement from actual requirements and measurements, not arbitrary defaults. Verify internal RAM, PSRAM, DMA constraints, model storage and simultaneous workload on target. Do not assume the N8R8 is sufficient until integration is measured.

Actual task definitions and known limitations are in the [component index](../src/esp32/components/INDEX.md); physical wiring is in [hardware](hardware/INDEX.md). Public interface changes, new dependencies, task/ownership changes and new paths require approval under [AGENTS.md](../AGENTS.md).
