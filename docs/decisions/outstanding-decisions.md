# Outstanding research and decisions | Owner checklist

These are unresolved matters, not requirements to research immediately. Resolve only when the associated feature is assigned or the owner supplies a decision. 

This is the single personal checklist for research, purchasing and decisions still needed. Not an agent knowledge source or authorization to implement. Update only when requested. Authoritative choices must be separately accepted in project documentation.

## Before resuming software work

- [ ] Review all initial Markdown files and remove superseded documents; confirm relative links and ignored reports.
- [ ] Verify Codex/Work account availability and actual root-only sandbox; no automatic downloads or permission escalation. Confirm existing toolchain can be invoked safely or run it manually.
- [ ] Confirm ESP-IDF version, current Git branch, editor paths and reproducible build setup; inspect 2 MB flash/disabled PSRAM config versus N8R8 hardware.
- [ ] Decide whether/how to track a reproducible sdkconfig.defaults and partition layout when needed; do not change configuration simply for documentation.

## Audio and local commands

- [ ] Confirm INMP441 L/R wiring, capture/sample alignment, conversion and actual microphone test.
- [ ] Choose ESP-SR AFE/WakeNet/MultiNet models, compatible versions and model storage; manually obtain required dependencies/assets only if necessary.
- [ ] Determine memory budget and integration checks for simultaneous speech, display and networking.
- [ ] Choose local command vocabulary and test sequential digit recognition (including repeated digits); decide timer valid range, confirmation, timeout, cancellation and fixed-phrase fallback if needed.
- [ ] Decide mic/cloud startup defaults and behavior of queued/in-flight audio or requests when disabled; retain manual-only mic enable.
- [ ] Decide timer replacement/cancel semantics and exact reminder color/interaction with competing lighting commands.

## Rotary encoder and manual UI

- [ ] Compare PEC11R datasheets and the exact two candidates: [PEC11R-4220K-S0024](https://www.amazon.com/dp/B00HKIMVHU) and [PEC11R-4215F-S0024](https://www.amazon.com/dp/B093P29XL8). Listings supplied by owner; specifications and availability not verified here. Neither is selected/purchased.
- [ ] Verify integrated pushbutton, detent/pulse count, shaft length and shape, knob fit, mounting bushing, contact life, electrical characteristics and price; choose a simple robust model.
- [ ] Purchase manually when ready; determine rear/edge mounting and GPIO allocation, rotation/press mapping and debounce strategy.
- [ ] Approve replacement component paths and removal of legacy input_service only when developing manual control; historical implementation remains in Git.

## Mirror, LCD and mechanical construction

- [ ] Research partially reflective mirror construction and affordable robust mirror/frame; measure actual dimensions (6 × 10 in was only a reference), thickness, reflectivity and light transmission.
- [ ] After mirror selection, choose LCD dimensions, resolution, controller/interface, brightness, contrast, backlight, voltage and ESP32 memory/bandwidth demand. Verify visible area, horizontal top-strip preference, connectors and cable bends.
- [ ] Test visibility through mirror in actual room lighting before committing to final layout.
- [ ] Decide one simple scrolling/paging method, default information view and navigation/settings behavior; no animations, cloud answer persists until explicit dismissal.
- [ ] Design/print backplate/supports and frame integration, open back with exposed secured MCU and perfboard, front-concealed wiring, vents/airflow and antenna clearance.
- [ ] Choose perfboard dimensions, connectors, supply capacity, insulation and strain relief; verify actual LED strip, buffer/resistors/capacitors and load. No custom PCB or exposed mains.

## Cloud AI

- [ ] Compare provider/model options, speech transcription or direct speech input, costs, quotas, latency, TLS/authentication and ESP32-compatible request format. No provider selected yet.
- [ ] Choose exact explicit invocation phrase, question capture/endpoint behavior, maximum recording/response size, errors/timeouts and cancellation. No automatic forwarding of ordinary local speech.
- [ ] Decide credential handling and owner-authorized testing without committing secrets or recordings. Confirm independent cloud disable and offline local behavior.

## Baseline acceptance

- [ ] Run owner hardware verification as each feature is integrated; record real results in technical validation documentation when accepted.
- [ ] Measure full-system resource use and stability before deciding whether existing ESP32-S3 is sufficient in practice; no processor upgrade assumed.
- [ ] Review completed feature reports, add personal code comments, approve and squash-merge accepted changes. Do not promote stretch goals until baseline and scope decisions are explicit.

Related tracked material: [baseline](baseline.md) and [hardware inventory](component-inventory.md).
