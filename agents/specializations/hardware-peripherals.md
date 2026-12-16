# Hardware and peripheral specialization

Scope: BME280/I²C, WS2812E/RMT and level shifting, GPIO/encoder hardware, power/signal integration and physical construction. Read [hardware index](../../docs/hardware/INDEX.md), [current contracts](../../docs/interfaces/current-contracts.md) and [baseline](../../docs/requirements/baseline.md).

- Use the central hardware_config header for implemented pin assignments; do not reserve pins for inactive features or assign new pins without approved hardware selection. Verify voltage, current, board/module pin restrictions, shared ground and relevant timing against manufacturer sources.
- Preserve known working driver behavior unless the task requires changes. Distinguish driver behavior from service policy. The lighting reminder is a persistent base state, not a long blocking override.
- The enclosure is open-back: MCU and perfboard intentionally exposed, mechanically secure, wiring hidden from the front. No custom PCB. Consider insulation, strain relief, ventilation, antenna clearance and safe low-voltage power; no exposed mains.
- Hardware validation, purchasing, downloads, wiring and measurements are owner responsibilities. Do not claim physical results from code inspection. No automatic downloads.
- Useful reference categories: [hardware](../../docs/references/hardware/INDEX.md) and [ESP-IDF](../../docs/references/esp-idf/INDEX.md).
