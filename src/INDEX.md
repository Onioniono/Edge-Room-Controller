# Source tree

- [Primary ESP32 firmware](esp32/INDEX.md) is the existing ESP-IDF application for room control.
- [Display firmware](display/INDEX.md) occupies the sibling `src/display/` directory. It is reserved for a second, independently built and flashed ESP-IDF application, not a component of the primary firmware. The directory exists; firmware initialization has not been performed.

See [baseline](../docs/baseline.md) and [architecture](../docs/architecture.md) for intended design. No common library, shared directory or cross-application source changes are authorized merely by this plan. Existing `raspberry_pi/`, if present, is inactive; no files or placeholders are authorized there.
