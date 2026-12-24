# Inactive proposed features

Not baseline requirements. No research, dependencies, interfaces, placeholders, GPIO reservations or mechanical provisions solely for these items. Promotion requires explicit owner approval and revised active requirements.

## First-generation ESP32-based possibilities

| Possibility             | Scope                                                                                                                                                                                                                                                |
| ----------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Touch / UI alternatives | Experiment with existing integrated capacitive touch through mirror; separate PCAP overlay, infrared sensing, advanced UI, gesture or removable magnetic rotary experiment only if pursued. No touch-dependent baseline behavior.                    |
| Power management        | Actual power measurement, graceful shutdown and persistent settings.                                                                                                                                                                                 |
| Timer expansion         | Multiple timers, snooze or more natural unrestricted duration parsing.                                                                                                                                                                               |
| Cloud expansion         | Multiple providers/models.                                                                                                                                                                                                                           |
| Wireless lantern        | Separate wireless MCU drives WS2812E lighting under primary controller lighting authority. ESP-NOW preferred candidate for compatible ESP32; local Wi-Fi alternative depending on MCU. Own supply, protocol and radio coexistence remain unselected. |

## Future generations (separate scope)

A larger, potentially monitor-sized mirror with a more powerful processor (Raspberry Pi or another SBC), one or more larger displays, advanced graphical interaction, and more capable local speech/AI processing may be pursued after the current project. Processor, division of responsibilities and hardware are not selected. The first generation is complete independently; no design provisions for a future generation are required.

No audio output is planned for the first generation. No custom PCB. See [baseline](baseline.md).
