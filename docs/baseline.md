# Baseline requirements

Intended first-generation standalone smart-room controller, not a statement of implementation or validation. See [architecture](architecture.md), [hardware](hardware/INDEX.md) and [outstanding decisions](outstanding-decisions.md).

## Processing and local functions

- Primary ESP32-S3-N8R8 owns room control. The dedicated Hosyond ESP32-S3 display board runs a separate ESP-IDF/FreeRTOS application for the user interface. Both applications use C; no SBC or secondary LCD is required.
- BME280 temperature, humidity and pressure are available for local display and approved interactions. Distinguish indoor sensor readings from external weather information.
- WS2812E RGB lighting supports static colors/brightness and temporary status acknowledgements.
- INMP441 and ESP-SR provide local wake-word and configured command recognition. Sensing, lighting, manual control, local voice commands (when microphone enabled), and timer remain offline-capable. No speaker, playback, or text-to-speech.

## Manual input and privacy

- Physical Bourns PEC11R-4215F-S0024 detented incremental rotary encoder with momentary pushbutton for settings/navigation and supported controls. A knob cap is optional during development. Replace legacy dedicated switches in an approved task, not by repurposing the legacy service.
- Microphone enable is manual only; disable by manual input or local voice. Disabled means no application voice acquisition/processing, voice commands or new question capture/submission. Voice cannot reenable it. This is software privacy, not electrical disconnection.
- Cloud AI permission is independent; disabling it prevents external AI requests without disabling local control or necessarily disabling weather/network connectivity. Boot defaults and handling of pending audio/requests remain open.

## Timer

- One background integer-minute countdown, configurable manually and by local voice. No internet, display dependency, multiple timers, snooze, recurrence or audible alarm.
- Preferred voice entry is sequential recognized digits after explicit timer invocation and confirmation; predefined duration phrases are fallback if sequential recognition is unreliable. Valid range, exact grammar, correction, timeout, cancellation and replacement behavior remain open.
- Expiry sets a persistent static lighting reminder as base state. Temporary acknowledgements restore that state; explicit manual/voice restore-default lighting dismisses it. No automatic dismissal or continuously changing reminder.

## Display and navigation

- One Hosyond 5-inch 800 x 480 IPS display behind a partially reflective mirror, driven by its onboard ESP32-S3. LVGL is the selected GUI library; panel driver and integration details await validation. Wired application-data communication between controllers; no wireless display link.
- One context-dependent static view at a time. Environment, weather, settings, timer, cloud answer and system information are supported contexts. Manual/local voice navigation; no animation or permanent simultaneous boxes. Prefer bright readable content on black, adjustable brightness and display/backlight off control.
- System information view presents per-core CPU load, chip temperature, internal RAM and PSRAM utilization, and uptime; metrics ownership/scope across the two controllers remains to be resolved. No detailed profiling or power measurement requirement.
- Display-dependent acquisition operates only when required by the active view or another authorized system operation; [architecture](architecture.md) defines task constraints. Scheduled weather refresh is independent of view selection.
- Integrated touch must not be needed for display operation or manual/voice navigation. Touch use through the mirror is experimental, not a baseline dependency; baseline uses encoder and voice.

## Networking, weather and cloud AI

- Shared Wi-Fi connection management is separate from weather and cloud AI logic on the primary controller. Network failures must not prevent local control.
- Retrieve local hourly forecasts approximately once per hour and cache the relevant data. Use a manually configured location; retrieve current conditions on demand. Retain the last successful forecast when offline and indicate its age or unavailability. Open-Meteo is the provisional provider, subject to later research.
- Explicit local invocation, with both microphone and cloud permission, captures an unrestricted question for remote transcription or suitable speech-input API and general Q&A. Ordinary local commands are not forwarded automatically. Provider/model, invocation phrase, question endpoint and bounds remain open. No required conversational history or cloud room-command interpreter.
- Display returned text in the same view region with priority until explicit manual/voice return to the default interface. One simple scrolling/paging method; no automatic return or animation. Background operations continue.

## Physical product

- Affordable partially reflective mirror targeting approximately 6 x 6 inches, one horizontal display near the upper center, with clean front and flexible rear concealment. Mirror selection follows display testing; material, thickness and whether to require rear PCAP compatibility remain open. See [physical and electrical design](hardware/INDEX.md).
- Breadboard/independent development supplies for testing; later removable 3D-printed frame enclosing the glass without drilling it, backplate, modular wiring and perfboard at most. No custom PCB. No resources, components, APIs or mechanical provisions introduced solely for [inactive features](proposed-features.md).
