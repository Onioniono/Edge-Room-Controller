# Component inventory

Existing hardware descriptions are taken from earlier documentation and owner development history; not a new physical inventory. Ordered hardware is not yet received, inspected or validated. See [pin map](pin-map.md) for implemented assignments.

## Existing equipment

| Component | Identified hardware | Use / status |
|---|---|---|
| Primary controller | ESP32-S3 DevKitC-1-compatible, ESP32-S3-WROOM-1-N8R8 | USB development power, 3.3 V GPIO. [Stage 1 boot](../validation-record.md#esp-sr-stage-1) reported 8 MiB flash and detected 8 MiB octal PSRAM. |
| Sensor | BME280 3.3 V breakout | I2C temperature, pressure, humidity; 0x76 configured, 0x60 chip ID. Previously owner-tested. |
| Microphone | INMP441 I2S MEMS | 3.3 V operation, 24-bit signed serial samples. Owner tested [audio acquisition](../validation-record.md#audio-bench-evidence) and [local wake and speech detection](../validation-record.md#esp-sr-stage-2). |
| LEDs | SEZO WS2812E ECO 5 V addressable RGB | 60 LEDs in firmware, GRB transmission. [Stage 3](../validation-record.md#esp-sr-stage-3) exercised voice-controlled lighting. Earlier documents called this WS2812B. The owner identified WS2812E. Verify the physical strip before changing timing or power assumptions. |
| Logic buffer | SN74AHCT125N | 5 V noninverting buffer for 3.3 V LED data. |
| Switches | Two toggle switches | GPIO10/11 remain defined but inactive in firmware. |
| Supporting parts | Resistors, electrolytic capacitors, breadboard, jumper wires | Existing prototyping equipment; final ratings and inventory not established. |
| LED development power | Adjustable 0-30 V, 0-2 A bench supply | Set to 5 V for strip/buffer. Owner reports successful operation of all LEDs in tested configurations; maximum brightness/current unverified. |

## Ordered, pending receipt and validation

| Item | Selection / status |
|---|---|
| Display assembly | [Hosyond 5-inch ESP32-S3 touchscreen, ASIN B0HDNS7B54](https://www.amazon.com/dp/B0HDNS7B54). Ordered; advertised IPS 800 x 480, 8 MB PSRAM, 16 MB flash, capacitive touch and expansion interfaces. Dedicated display application. Actual PCB/panel identity, brightness, current, connector/pinout and touch independence require verification. |
| Rotary encoder | [Bourns PEC11R-4215F-S0024](https://www.bourns.com/docs/Product-Datasheets/PEC11R.pdf), six-pack ordered. Detented incremental quadrature with pushbutton; verify physical variant and electrical connections before use. Knob cap deferred. |

## Outstanding or deferred purchases

| Item | Selection criteria / decision |
|---|---|
| Mirror | Target approximately 6 x 6 in; select after display tests. Specialized smart mirror glass and generic partially reflective mirror remain candidates. |
| Display connector cables / adapters | Verify included cables, connector family, pinout and breadboard access before purchasing. |
| Permanent power supply / distribution | Determine regulated 5 V and 3.3 V arrangement from verified requirements and measurements. |
| Knob, frame, backplate and mounts | Knob optional until final assembly; removable printed frame/backplate, dimensions after physical layout. |
| Perfboard, wiring and passives | Breadboard first; final dimensions, connectors, insulation and ratings after electrical design. No custom PCB. |

Do not assume an ordered item is validated or that exposed pins are available. See [outstanding decisions](../outstanding-decisions.md) and [physical/electrical design](INDEX.md).
