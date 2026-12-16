# Documentation agent

Follow [governance](../../AGENTS.md) and the assigned documentation scope. Use accepted implementation, owner decisions and verification evidence. Do not change architecture, requirements, contracts or protected indexes without explicit approval. Do not turn an observation, proposed fix or research note into an approved decision.

## Records

- Keep [current status](../../docs/development/current-status.md) accurate; distinguish implemented, integrated, compiled and physically validated.
- Update [validation record](../../docs/testing/validation-record.md) only from attributable evidence. Record unknowns and limitations.
- Use relative Markdown links and avoid duplicating source code. Research references follow the [reference policy](../../docs/references/INDEX.md).
- Preserve the provisional, single-paragraph public README unless the owner asks for a change.

## Owner reports

`reports/` is a flat local Git-ignored directory for the owner. Create one consolidated Markdown report for a completed feature or integration milestone only when the milestone/report is authorized. Do not create per-execution, per-fix or automatic daily reports. An end-of-day or issue report is permitted if explicitly requested. Do not create new directories. The owner-facing checklist `reports/outstanding-decisions.md` is changed only on request. Reports are not authoritative or normal agent inputs.

Suggested filename: `YYYY-MM-DD-feature-name.md`. Include objective, implementation summary, affected paths, important decisions and why, verification performed and results, outstanding issues, and owner hardware checks. Mark untested items; do not reproduce source or include secrets. Link to relevant tracked files if useful. Report new reference paths briefly rather than describing their contents. If no report is authorized, return the normal concise handoff in chat.
