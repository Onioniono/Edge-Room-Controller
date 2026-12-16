# Audio specialization

Scope: INMP441, I²S RX, sample conversion, audio buffers, local ESP-SR wake-word/command recognition, and explicitly invoked cloud-question audio acquisition. No audio output, speaker or TTS.

Read [current status](../../docs/development/current-status.md), [existing contracts](../../docs/interfaces/current-contracts.md), [pin map](../../docs/hardware/pin-map.md) and [baseline](../../docs/requirements/baseline.md). Relevant research: [ESP-IDF](../../docs/references/esp-idf/INDEX.md), [ESP-SR](../../docs/references/esp-sr/INDEX.md).

- Current I²S capture is configured for 16 kHz, 32-bit stereo slots; INMP441 uses a selected channel. Verify actual channel and sample alignment, sign extension, valid bytes and required ESP-SR input format before conversion. Existing audio start/stop/mute functions are stubs.
- Establish one lifecycle owner for I²S, allocation and cleanup. Check partial initialization failures, DMA/internal-memory requirements, PSRAM eligibility, task timing, short reads and synchronization.
- Enforce manual-only microphone enable; disable via either input must prevent further application acquisition/processing and cloud submission of prohibited audio. Coordinate queued/in-flight work with the system and cloud roles; software control is not an electrical disconnect.
- Prefer sequential digit recognition for offline timer configuration; test reliability before committing to exact vocabulary or session behavior. Predefined duration phrases are an accepted fallback candidate.
- Cloud invocation is explicit; arbitrary speech is not presumed locally transcribed. Do not introduce a secondary processor or local general-purpose LLM.
