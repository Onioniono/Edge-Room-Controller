# Approved design directions

This register records owner-approved engineering and organizational decisions; the decisions below reflect the discussion, not a new firmware implementation. Detailed requirements live in [baseline](../requirements/baseline.md).

| ID | Decision | Rationale / effect |
|---|---|---|
| D01 | ESP32-S3-only baseline; secondary processor inactive | Standalone local operation; no speculative dependencies. |
| D02 | One static display box with persistent cloud-answer view | Simple UI and low graphics demand; explicit return to default. |
| D03 | Manual knob interface, mechanical encoder with pushbutton preferred | Avoid adding many dedicated switches; monitor-style interaction. |
| D04 | Software privacy settings, manual-only mic enable | User controls reactivation; cloud and mic settings independent. |
| D05 | One offline timer and persistent static reminder | Prevent forgotten tasks after expiration; acknowledgements return to reminder. |
| D06 | Sequential digit voice entry preferred, fixed phrases fallback | Flexible offline durations without unrestricted local transcription. Exact grammar unapproved. |
| D07 | Explicit cloud question invocation, general Q&A text only | Separate local commands from arbitrary remote questions; no speaker. |
| D08 | Open-back mirror, exposed MCU and perfboard; no custom PCB | Owner's aesthetic and fabrication preference. |
| D09 | Retire legacy input_service through Git history | Replace rather than repurpose when approved; no separate archive tree. |
| D10 | Standard Markdown, tracked organizational/agent docs, ignored reports | Shared repository knowledge, public transparency, personal reporting kept local. |
| D11 | Agent-maintained Markdown references only in existing categories | Reuse research while limiting structure changes and preventing downloads. |
| D12 | Sequential bounded agent tasks, approved interfaces and human acceptance | Avoid uncontrolled work and preserve engineering oversight. |
| D13 | Project root-only access; no automatic downloads | Protect unrelated files and keep control with owner. |
| D14 | Keep Edge-Room-Controller name; defer distinctive name | No rename or branding commitment now. |

Do not infer approval for exact hardware, commands, timing, cloud provider, new files or source edits from these decisions. See [outstanding decisions](outstanding-decisions).
