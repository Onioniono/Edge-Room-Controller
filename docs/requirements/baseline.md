# Baseline requirements

Status: Owner-approved baseline requirements.

These describe the intended standalone system, not completed firmware. See [current status](../development/current-status.md) for implementation evidence. The official project identity is Edge-Room-Controller.

## Processing and sensing

- The ESP32-S3-N8R8 is the only required processor. The baseline functions without a Raspberry Pi or other secondary controller.
- Acquire temperature, humidity and pressure from the BME280. Display selected local information and make it available to approved user interactions. No external weather service is implied by the environmental display.
- Control WS2812E RGB lighting with static colors/brightness and transient status acknowledgements. Normal lighting and reminder behavior must remain coherent.
- Use INMP441 audio input for local wake-word and configured command recognition through ESP-SR. Ordinary room-control functions remain usable without internet when microphone is enabled. No speaker, audio playback or text-to-speech.

## Manual interface and privacy

- A physical knob-style interface is mandatory for settings, navigation and supported functions; a detented mechanical incremental rotary encoder with integrated pushbutton is preferred. Exact model and interaction mapping are open.
- Replace the dedicated switch-based interface through an approved development task; use software-controlled microphone and cloud settings. Existing input_service is not the intended replacement implementation. The directory for input_service has since been deleted.
- Microphone can be enabled only via manual input. It can be disabled by manual input or a local voice command. Disabled means no voice commands, no application audio acquisition/processing for voice and no new cloud question capture/submission. Voice must never reenable it. Resolve shutdown of active/queued audio explicitly during design.
- Cloud access is independent of microphone state. Disabling cloud prevents external AI requests while allowing local control. Startup defaults for both controls are undecided; do not infer them from current zero-initialized variables. This is software privacy, not a physical disconnect.

## Offline timer

- One user-configurable integer-minute countdown runs in the background independently of the display, with no internet requirement. Manual input supports a selectable duration (valid range to be decided). Voice initiation/configuration is local.
- Preferred voice entry: invoke timer configuration, recognize digits sequentially, then confirm the assembled duration. E.g., nine, zero means 90 minutes; actual grammar, confirmation, cancellation, timeout, maximum duration and recognition accuracy require evaluation. Predefined duration phrases are an acceptable fallback if sequential recognition is not reliable enough. Multiplication is not the selected approach.
- On expiry, set a persistent static timer-reminder base lighting state. Temporary acknowledgements still operate and return to that state. Reminder remains indefinitely until explicit manual or local voice action restores the normal/default lighting state. No continuously changing reminder, audible alarm, automatic dismissal, snooze or recurring expirations. Multiple simultaneous timers are outside baseline.
- Behavior when setting a new timer while one is active, cancelling an active timer, or issuing competing lighting commands is to be decided before implementation. Do not silently select priority rules or exact color.

## Display and cloud questions

- One ESP32-driven LCD behind a partially reflective mirror. One context-dependent static box/view, not simultaneous permanent boxes. Default view presents selected information; settings replaces the same view. Manual and local voice commands navigate supported views. No animations; update when content changes.
- Explicit voice invocation (illustrative phrase: Ask a question) begins acquisition of an unrestricted question only if microphone and cloud permissions permit it. Ordinary local speech is not automatically sent to cloud. Exact trigger phrase and question endpoint remain open.
- Cloud AI is for general informational answers, not a required cloud room-control interpreter. Use cloud transcription or a suitable speech-input API as needed; unrestricted local transcription is not assumed. Provider, model, authentication, budgets and network behavior are open. No required conversational history or audio output.
- Show the cloud text answer in the same box as a higher-priority view; keep it until the user manually or by voice returns to the default interface. Background services continue. Choose one simple scrolling or paging method during design; no auto-return or animations. Error/cancellation presentation is open.
- Provide a selectable system information view presenting basic internal ESP32-S3 statistics, including CPU utilization, chip temperature, internal RAM utilization, PSRAM utilization, and system uptime. Detailed profiling, estimated electrical power consumption, and external power-monitoring hardware are not required.
- Display-dependent data acquisition shall operate only when required by the active display view or another authorized system operation.
	- The existing `environment_service` shall retain its periodic task architecture and use conditional measurement acquisition to avoid unnecessary refactoring of its validated implementation.
	- The `bme280` driver and `i2c_bus` shall retain their established architecture unless a functional requirement necessitates changes.
	- Internal system monitoring and any additional display-dependent acquisition tasks shall preferably use a blocked-task architecture when inactive.
	- Shared communication interfaces and independent background services shall remain operational as required, regardless of the active display view.

## Physical baseline

- Affordable, robust, partially reflective mirror and frame; roughly 6 × 10 inches was an initial reference, not a fixed dimension. Select mirror first, then LCD dimensions/interface and wiring clearance. Preference: a horizontally oriented small top region, without reserving firmware resources for future displays.
- Use modular wiring and perfboard at most; no custom PCB. Owner intends an open-back assembly with exposed, secured MCU and perfboard, likely 3D-printed backplate/supports, concealed front-facing wiring and ventilation as needed.

## Scope control

[Development constraints](development-constraints.md), [approved decisions](../decisions/approved-decisions.md) and [architecture](../architecture/INDEX.md) supplement this document. [Stretch goals](../stretch-goals/INDEX.md) are excluded. No unselected hardware model, API or task design is implied by these requirements.
