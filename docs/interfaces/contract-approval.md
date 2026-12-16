# Contract approval process

Use interface-first planning when a feature crosses component boundaries. Before implementation, the planning agent proposes the minimum shared header and behavioral contract; the owner accepts it. The accepted contract becomes the common baseline for sequential or explicitly authorized parallel work. Do not change a contract silently because one component finds it inconvenient.

A proposed contract should identify:

- Producer/consumer and owner of state, initialization and cleanup.
- Public C declarations, data types, units, ranges, validity and error returns.
- Blocking/timeout semantics, queue ownership, buffer lifetime, memory capabilities and synchronization requirements.
- Expected state transitions, failure/cancellation behavior and verification criteria.
- Exact source/header/document paths to create or change and dependencies.

No future declarations are preapproved by this template. If a conflict appears, report it, propose a minimal revision and obtain approval before propagating it. In parallel work, all participants must use the same approved contract revision; branch from a common committed baseline. No independent incompatible edits. See [workflow](../development/workflow.md).
