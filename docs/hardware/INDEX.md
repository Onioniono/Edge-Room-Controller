# Hardware design

[Component inventory](component-inventory.md) records identified hardware and selection status. [Pin map](pin-map.md) maps firmware symbols to physical connections. Neither authorizes new allocations.

## Physical arrangement

Select a robust, affordable partially reflective mirror/frame first (roughly 6 × 10 in was an initial reference, not fixed). Fit a horizontal LCD region near the top after measuring usable area, depth, optical transmission, connectors and cable clearance. Test visibility in ambient lighting. A detented rotary encoder with pushbutton mounts behind or near the edge like a monitor control.

Keep front wiring concealed; rear MCU and perfboard intentionally exposed but mechanically secured, likely on 3D-printed supports/backplate. Provide insulation, strain relief, airflow and antenna clearance. No custom PCB, exposed mains or accommodation solely for stretch features.

## Prototype power and signals

```text
USB -> ESP32-S3 -> 3.3 V -> BME280, INMP441
External regulated 5 V -> SN74AHCT125N, WS2812E
GPIO7 -> SN74AHCT125N -> series resistor -> WS2812E DIN
All required low-voltage grounds common
```

Historical design values (not final measured assembly): SN74AHCT125N channel 1 pin 1 /OE low, pin 2 input, pin 3 output, pin 14 5 V, pin 7 ground; 330–470 Ω data series resistor, 470–1000 µF bulk capacitor near strip power input, 0.1 µF buffer supply decoupling. Verify actual ratings, polarity and wiring. Legacy switch inputs use pull-ups, active-low; mic L/R selection requires confirmation.

Do not power strip from GPIO or assume board/USB regulator handles final loads. Size regulated supplies for simultaneous loads and avoid backfeeding; verify appropriate level shifting, pull-ups, common ground and electrical insulation. LCD/encoder supply and interface undecided. Owner verifies wiring/current and performs assembly. See [outstanding decisions](../outstanding-decisions.md).
