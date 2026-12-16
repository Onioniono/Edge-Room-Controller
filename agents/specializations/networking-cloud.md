# Networking and cloud specialization

Scope: ESP32 Wi-Fi, HTTPS, cloud speech input/transcription and general question answering; text response delivered to display. Read [baseline](../../docs/requirements/baseline.md), [system overview](../../docs/architecture/system-overview.md) and [networking references](../../docs/references/networking/INDEX.md).

- Cloud invocation is explicit (e.g. Ask a question); exact phrase and audio end detection remain open. Do not forward ordinary local commands or ambient microphone data by default.
- Enforce cloud permission before capture intended for submission and before external transmission; design cancellation/failure behavior with audio/system roles. When disabled or offline, ordinary local commands and timers must remain usable. Manual enable is required for microphone.
- Provider, model, speech-to-text strategy, authentication and request limits are undecided. Do not implement provider registries, multiple backends or Pi integration for hypothetical expansion. No conversation history required; no audio output.
- Use bounded recording/response sizes, timeouts, TLS verification and error reporting; keep sensitive data out of logs, Git and documentation. Never make live paid API calls or use credentials unless explicitly authorized. Product-runtime cloud behavior is distinct from agent research permissions.
- No automatic downloads, external shell requests or access beyond workspace scope. Propose provider and dependency choices for owner review before integration.
