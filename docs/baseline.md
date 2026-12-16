# Baseline requirements

Intended standalone product, not a statement of implementation or validation. See [architecture](architecture.md), [hardware](hardware/INDEX.md) and [outstanding decisions](outstanding-decisions.md).

## Processing and local functions

- ESP32-S3-N8R8 is the only required processor. Firmware uses C, ESP-IDF, and FreeRTOS. No secondary controller dependency.
- BME280 temperature, humidity, and pressure are available for local display and approved interactions; no external weather service required.
- WS2812E RGB lighting supports static colors/brightness and temporary status acknowledgements.
- INMP441 and ESP-SR provide local wake-word and configured command recognition. Sensing, lighting, manual control, local voice commands (when microphone enabled), and timer remain offline-capable. No speaker, playback, or text-to-speech.

## Manual input and privacy

- Physical knob-style settings/navigation and supported controls; conventional detented incremental rotary encoder with pushbutton preferred. Replace legacy dedicated switches in an approved task, not by repurposing the legacy service.
- Microphone enable is manual only; disable by manual input or local voice. Disabled means no application voice acquisition/processing, voice commands or new question capture/submission. Voice cannot reenable it. This is software privacy, not electrical disconnection.
- Cloud permission is independent; disabling it prevents external AI requests without disabling local control. Boot defaults and handling of pending audio/requests remain open.

## Timer

- One background integer-minute countdown, configurable manually and by local voice. No internet, display dependency, multiple timers, snooze, recurrence or audible alarm.
- Preferred voice entry is sequential recognized digits after explicit timer invocation and confirmation; predefined duration phrases are fallback if sequential recognition is unreliable. Valid range, exact grammar, correction, timeout, cancellation and replacement behavior remain open.
- Expiry sets a persistent static lighting reminder as base state. Temporary acknowledgements restore that state; explicit manual/voice restore-default lighting dismisses it. No automatic dismissal or continuously changing reminder.

## Display and cloud

- One ESP32-driven LCD behind a partially reflective mirror; one context-dependent static view at a time. Environment information, settings, timer, cloud answer and system information are supported contexts. Manual/local voice navigation; no animation or permanent simultaneous boxes.
- System information view presents per-core CPU load, chip temperature, internal RAM and PSRAM utilization, and uptime. No detailed profiling or power measurement requirement.
- Display-dependent acquisition operates only when required by the active view or another authorized system operation; [architecture](architecture.md) defines task constraints.
- Explicit local invocation, with both microphone and cloud permission, captures an unrestricted question for remote transcription or suitable speech-input API and general Q&A. Ordinary local commands are not forwarded automatically. Provider/model, invocation phrase, question endpoint and bounds remain open. No required conversational history or cloud room-command interpreter.
- Display returned text in the same view region with priority until explicit manual/voice return to the default interface. One simple scrolling/paging method; no automatic return or animation. Background operations continue.

## Physical product

- Affordable, robust partially reflective mirror, one horizontal LCD region near the top, clean front and open rear with secured exposed low-voltage electronics. Mirror selected before LCD; no fixed dimensions/model. See [physical and electrical design](hardware/INDEX.md).
- Modular wiring and perfboard at most; no custom PCB. No resources, components, APIs or mechanical provisions introduced solely for [inactive features](proposed-features.md).
