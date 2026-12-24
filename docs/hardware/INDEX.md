# Hardware design

[Component inventory](component-inventory.md) records identified hardware and selection status. [Pin map](pin-map.md) maps implemented firmware symbols to physical connections. Neither authorizes new allocations.

## Physical arrangement

Target a compact approximately 6 x 6 in partially reflective mirror; select after testing the ordered Hosyond display. Place its rectangular screen near the upper center. Evaluate brightness, contrast, black levels, optical transmission, actual module dimensions and cable clearance. Specialized 3 mm smart mirror glass and generic two-way mirror are candidates; rear capacitive compatibility is unresolved, not necessary for baseline interaction.

Use a detented encoder with pushbutton behind or near the edge; knob cap optional during development. Breadboard for functional testing. Design a removable 3D-printed frame enclosing the mirror without drilling or fastening through the glass, and a backplate/mounts after obtaining and testing hardware. Rear controllers, wiring and perfboard may remain exposed or sit behind the display; no strict concealment requirement. Provide insulation, strain relief, airflow and antenna clearance. No custom PCB, exposed mains or accommodation solely for stretch features.

## Prototype power and signals

```text
USB 5 V -> primary ESP32-S3 board -> onboard 3.3 V -> BME280, INMP441
Separate USB 5 V -> Hosyond display board (verify board input)
Bench supply set to 5 V (2 A maximum) -> SN74AHCT125N, WS2812E
GPIO7 -> SN74AHCT125N -> series resistor -> WS2812E DIN
Wired interprocessor data link (UART preferred; pins/protocol TBD)
Common signal ground; independent positive supply outputs not tied together
```

Historical design values (not final measured assembly): SN74AHCT125N channel 1 pin 1 /OE low, pin 2 input, pin 3 output, pin 14 5 V, pin 7 ground; 330-470 ohm data series resistor, 470-1000 uF bulk capacitor near strip power input, 0.1 uF buffer supply decoupling. Verify actual ratings, polarity and wiring. Legacy switch inputs use pull-ups, active-low; mic L/R selection requires confirmation. Owner reports all 60 LEDs operated on the bench supply in tested configurations; maximum brightness/current unverified.

## Final power and connections

Target regulated 5 V and 3.3 V rails; final regulator arrangement, supply ratings and distribution deferred until simultaneous loads are established. Do not power strip from GPIO or assume board/USB regulator handles final loads. Avoid backfeeding, including across data lines when a controller is unpowered; verify appropriate level shifting, pull-ups, common ground and electrical insulation. Display connector/pin availability, interprocessor wiring, encoder connections and final GPIO allocation require verification and approval. Owner performs assembly and electrical checks. See [outstanding decisions](../outstanding-decisions.md).
