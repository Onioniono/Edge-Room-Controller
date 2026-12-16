# RTOS architecture

## Observed implementation

| Task | Stack (bytes) | Priority | Trigger |
|---|---:|---:|---|
| environment_task | 4096 | 5 | Periodic 30,000 ms delay after acquisition |
| lighting_task | 4096 | 5 | Queue (8 entries); blocks waiting for commands |
| input_task | 3072 | 4 | Poll every 500 ms; legacy switches |
| system_manager_task | 3072 | 3 | Queue (8 entries); waits for events |
| audio | Not created | Not assigned | Start function is a stub |

Source: each service C file and system_manager.c in [components](../../src/esp32/components/INDEX.md). ESP-IDF sdkconfig reports 100 Hz tick rate; all current feature/test flags in system_config.h are zero. These are implemented definitions, not evidence all tasks execute concurrently in the snapshot.

The lighting task currently uses `vTaskDelay(pdMS_TO_TICKS(command.duration_ms))` for temporary override, blocking queue consumption during the delay. A persistent reminder must not be represented as an indefinite delay. The system manager sends 500 ms acknowledgements. The BME280 measurement period is a delay-based loop, not a guaranteed fixed-frequency deadline.

## Design principles for future approved work

- Select task boundaries, priorities, stack sizes and core affinity only when actual requirements and resource measurements support them. Do not assume separate tasks for every service.
- Audio acquisition needs continuous bounded reads and timely processing; UI updates and network latency must not starve it. Timer countdown must not busy-wait. Use appropriate FreeRTOS timing facilities and explicitly convert milliseconds to ticks where required.
- Define shared state ownership, synchronization, queue capacity, blocking and error behavior before implementation. ISRs, if used, perform minimal time-critical work and defer lengthy processing.
- Verify internal heap, PSRAM, stacks, DMA compatibility and scheduling together on the target when the owner integrates features. No current end-to-end performance measurements are available.

See [current status](../development/current-status.md) and [verification plan](../testing/verification-plan.md).
