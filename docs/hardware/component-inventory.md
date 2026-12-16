# Component inventory

Existing hardware descriptions are taken from the earlier project documentation and owner development history; not a new physical inventory. Code-specific details are cross-checked against the supplied source snapshot.

## Existing equipment

| Component | Identified hardware | Use / status |
|---|---|---|
| Controller | ESP32-S3 DevKitC-1-compatible, ESP32-S3-WROOM-1-N8R8 | 8 MB flash, 8 MB PSRAM hardware; USB development power; 3.3 V GPIO. Current sdkconfig does not use full memory capacity. |
| Sensor | BME280 3.3 V breakout | I²C temperature, pressure, humidity; 0x76 configured, 0x60 chip ID. Previously owner-tested. |
| Microphone | INMP441 I²S MEMS | 3.3 V operation, 24-bit signed serial samples; acquisition not yet validated. |
| LEDs | WS2812E ECO 5 V addressable RGB | 60 LEDs in firmware; GRB transmission. Earlier documents called this WS2812B; owner identified WS2812E. Verify exact physical strip before changing timing or power assumptions. |
| Logic buffer | SN74AHCT125N | 5 V noninverting buffer for 3.3 V LED data. |
| Switches | Two toggle switches | Legacy mic mute/cloud enable GPIO inputs; planned retirement. |
| Supporting parts | Resistors, electrolytic capacitors, breadboard, jumper wires | Existing prototyping equipment; final ratings and inventory not established. |
| LED power | External 5 V source | Verify current capacity, connections and final load. |

## Needed but not selected/purchased as of documentation setup

| Item | Selection criteria / decision |
|---|---|
| Rotary encoder and knob | Preferred: Bourns PEC11R incremental mechanical family, detents, momentary pushbutton, threaded mounting, shaft/knob fit and durability. Exact SKU open. |
| Mirror and frame | Affordable, robust, sufficient partial reflectivity/light transmission. Select before LCD. |
| LCD | ESP32-compatible controller/interface, fit, brightness/contrast through mirror, resource use and cable clearance. No fixed resolution or model. |
| Backplate and mounts | Likely 3D printed, open back, secure components and ventilate as needed. |
| Perfboard and wiring | Final dimensions, connectors, insulation and power distribution determined after layout. No custom PCB. |

Do not assume a candidate has been purchased or allocate pins before selection. The local owner checklist is `reports/outstanding-decisions.md`. See [pin map](pin-map.md), [electrical design](power-signal-architecture.md) and [mechanical design](mechanical-design.md).
