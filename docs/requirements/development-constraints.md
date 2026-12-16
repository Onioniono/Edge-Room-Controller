# Development constraints

These constraints apply to baseline design and development. Agent permission details are governed by [AGENTS.md](../../AGENTS.md).

| Area | Constraint |
|---|---|
| Processor | Existing ESP32-S3-N8R8; verify resource use rather than assuming all simultaneous workloads fit. No secondary dependency. |
| Firmware | C, ESP-IDF and FreeRTOS; retain modular component structure unless explicitly approved otherwise. |
| Interfaces | Public contracts and hardware assignment changes require owner approval; keep ownership and units explicit. |
| Offline operation | Sensing, lighting, manual control, local voice commands and timer must not depend on cloud connectivity. |
| Privacy | Manual-only microphone enable; manual/voice disable; independent cloud permission. No audio output. |
| Display | One static context-dependent view; no animation or speculative second display support. |
| Physical | No custom PCB; modular wiring/perfboard, open back with exposed low-voltage electronics, safe mounting and insulation. |
| Scope | No speculative stretch-goal code, placeholders, reserved resources, API dependencies or component directories. |
| Verification | Owner purchases and physically tests hardware; agents report actual software evidence and limits. |
| Filesystem | Repository root only; no autonomous access beyond it, no automatic downloads or installations. |
| Documentation | Standard Markdown; requirements and architecture owner-controlled; bounded references; reports local only. |

Do not prescribe a selected LCD, encoder SKU, cloud service, partition layout, timer grammar or new GPIO before the corresponding owner-approved design. Maintain the existing working subsystems during integration. Security restrictions and project authorization are independent of whether a tool technically permits an operation.
