# Component responsibilities

Target responsibilities are conceptual, not authorization to create files.

| Existing component | Responsibility and boundary |
|---|---|
| hardware_config | Central implemented pin definitions; no speculative assignments. |
| i2c_bus | Initialize and provide the I²C bus handle. |
| bme280 | Device registers, calibration, compensation and measurements. |
| environment_service | Periodic sensor acquisition; future approved interface for latest values, not direct display rendering. |
| ws2812 | RMT transport, pixel buffer and output. |
| lighting_service | Own lighting policy, base mode, brightness and temporary overrides. |
| system_manager | Initialize/start services, receive system-wide events and coordinate shared state; current integration partial. |
| input_service | Legacy dedicated switch polling; to be replaced in a separately approved task and then removed from active tree. |
| i2s_bus | I²S RX lifecycle and byte reads; choose one initialization owner with audio service. |
| audio_service | Audio acquisition/buffers, sample conversion and speech pipeline coordination; current init only. |
| command_router | Empty local directory in snapshot; planned local command dispatch, not implemented. |

## Remaining baseline responsibilities

The design requires local recognition, manual rotary input, timer state, display rendering/view selection, Wi-Fi and explicit cloud question processing. Component names, APIs, dependencies and scheduling are not decided by this list. Propose them in the task plan. Do not create empty components in advance. The system manager should not absorb driver details; services should not independently change shared policy.

Current dependency relationships are in [source index](../../src/esp32/components/INDEX.md) and [current contracts](../interfaces/current-contracts.md). Resolve shared ownership and potential dependency cycles at integration, not through speculative architecture.
