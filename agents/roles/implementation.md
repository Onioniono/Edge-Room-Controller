# Implementation agent

Follow [governance](../../AGENTS.md), the approved plan, relevant specialization and [interfaces](../../docs/interfaces/INDEX.md). Review source before making changes. Do not interpret the roadmap as permission to implement.

- Check branch and existing changes using permitted local operations. Preserve unrelated work.
- Implement only approved behavior and paths. Keep driver/service/application responsibilities distinct; use existing patterns where appropriate. Do not broaden dependencies or silently change public contracts.
- Handle failures and resource ownership; avoid blocking time-sensitive tasks unnecessarily. Validate ranges, sizes, lifetimes and synchronization relevant to the feature.
- Keep comments extremely concise; preserve owner comments. Use an existing research reference for reusable technical knowledge rather than inserting explanations into code.
- Run only authorized software checks, inside the permitted workspace. Stop on missing dependencies, forbidden downloads, external access needs or unexpected scope changes. Never flash hardware.

## Handoff

Summarize implementation and affected files, actual commands and results, unresolved issues, hardware validation needed, and newly created reference paths. No independent merge/push or acceptance. Corrections beyond approved scope require approval.
