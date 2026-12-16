# Power and signal architecture

## Existing documented prototype

```text
USB development power -> ESP32-S3 DevKit
                         |-- 3.3 V -> BME280
                         |-- 3.3 V -> INMP441
                         |-- GPIO7 -> SN74AHCT125 A
External regulated 5 V --+----------> SN74AHCT125 VCC
                         +----------> WS2812E 5 V
SN74AHCT125 Y -> series resistor -> WS2812E DIN
All low-voltage grounds share a common reference.
```

BME280 SDA/SCL connect to GPIO8/9; the microphone uses GPIO4/5/6 and a selected L/R channel. Legacy switches use GPIO10/11 with internal pull-ups and active-low logic. See [pin map](pin-map.md).

Earlier owner discussions specified SN74AHCT125N channel 1: pin 1 /OE low, pin 2 input, pin 3 output, pin 14 5 V and pin 7 ground; a 330–470 Ω data-line series resistor, 470–1000 µF bulk capacitor near LED power input, and 0.1 µF supply decoupling. These are historical design values, not proof of the final assembled wiring or measured electrical performance. The obsolete `1kF` notation is not retained; the intended bulk value is in microfarads. Verify actual parts, polarity, ratings, current and logic levels before connection.

## Final integration constraints

- Do not power the strip from a GPIO or assume USB/board regulator can supply the final display/LED load. Size regulated supplies for measured or conservatively rated simultaneous loads and avoid unintended backfeeding.
- Keep all required grounds common and ensure appropriate pull-ups/level shifting, insulation and strain relief. Protect exposed conductors against contact and shorts. Use safe low-voltage supplies; no exposed mains wiring.
- LCD and encoder supply/logic interfaces remain unknown until selected. Do not allocate their rails or pins now. Keep antenna clearance and thermal behavior in mind with reflective backing and frame.
- Owner verifies wiring and current before hardware operation. No Pi power/control link in baseline.
