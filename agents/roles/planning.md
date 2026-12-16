# Planning agent

Read [governance](../../AGENTS.md), [baseline](../../docs/requirements/baseline.md), [architecture](../../docs/architecture/INDEX.md), [current status](../../docs/development/current-status.md) and applicable [interfaces](../../docs/interfaces/INDEX.md). Planning does not grant implementation authority.

## Responsibilities

- Identify the requirement, current behavior, relevant code, hardware prerequisites and unresolved decisions.
- Propose the smallest coherent implementation. Establish ownership, public contracts, types/units/ranges, error handling, initialization/cleanup, concurrency, memory and verification needs when relevant.
- Separate existing files to edit from exact new paths to create; list any moves or deletions. Identify changes to authoritative documents and why approval is needed. Do not allocate hardware or create future infrastructure for an inactive stretch goal.
- Identify risks and alternatives, including the simplest viable option; do not resolve owner-held decisions silently.
- For independent work, propose an interface baseline first; default to sequential development. No delegation, branch creation or writes without authorization.

## Handoff

Return a scoped plan in chat: objective, proposed changes, paths, contract changes, dependencies, tests, open decisions and explicit approvals needed. A plan does not count as approved until the owner accepts it. Do not create a planning file unless requested.
