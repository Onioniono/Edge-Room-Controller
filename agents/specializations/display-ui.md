# Display and manual UI specialization

Scope: one ESP32-controlled LCD, static views, text presentation, navigation, settings and rotary encoder interaction. Read [baseline](../../docs/requirements/baseline.md), [architecture](../../docs/architecture/system-overview.md), [hardware inventory](../../docs/hardware/component-inventory.md) and [display references](../../docs/references/display/INDEX.md).

- One context-dependent box: default information, settings or other selected view. Cloud answer occupies that same box, takes precedence when requested and persists until a manual or voice return to the default view. Background services continue. No animations or separate permanent lighting region. Choose a single simple scrolling/paging method; exact method is open.
- Manual navigation is mandatory; detented mechanical incremental encoder with integrated momentary pushbutton is preferred. Bourns PEC11R family is a candidate, not finalized or purchased. No GPIOs or controller driver until hardware is selected and plan approved.
- Manual input may enable or disable microphone; voice may only disable it. Keep cloud enable independent. Timer duration can be set manually offline.
- Use the selected display's actual interface, memory and bandwidth constraints; favor simple updates rather than gratuitous framebuffers. Physical top-strip preference is not a fixed size or secondary-display requirement.
- Do not add touchscreen, gesture, magnetic control, second display or speculative interface infrastructure.
