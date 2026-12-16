# System and command specialization

Scope: lifecycle coordination, application state, local commands, timer logic, service interactions and privacy policy. Read [baseline](../../docs/requirements/baseline.md), [component responsibilities](../../docs/architecture/component-responsibilities.md), [RTOS architecture](../../docs/architecture/rtos-architecture.md) and [existing contracts](../../docs/interfaces/current-contracts.md).

- System manager coordinates shared policy; individual services own their subsystem state. Route user actions to the appropriate service using approved contracts. Avoid unnecessary queues/tasks and avoid cyclic dependencies where practical.
- One offline countdown, configured manually or by local voice. Prefer a bounded digit-entry session; actual limits/confirmation/timeout require design approval. Expire once; static reminder persists as the base light, temporary acknowledgements naturally restore it, explicit default-light command dismisses it. No repeat, snooze or multiple simultaneous timers.
- Keep display view state independent of ongoing service operation. Mic can only be enabled by manual input and can be disabled by either path; cloud access independently gated. Explicit local invocation starts the cloud-question path if enabled.
- Legacy input_service remains current source until an approved replacement task removes it. Preserve its old implementation through Git history, not a second active source tree.
- Use [architecture references](../../docs/references/architecture/INDEX.md) as supplementary research. Do not invent interfaces or priority values for unimplemented tasks without approval.
