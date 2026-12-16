# Agent and Git workflow

Default: bounded sequential work on one owner-approved feature branch. The stable branch in the archive is `baseline`; verify live status. GitHub backs up accepted tracked work and provides a public showcase. Obsidian is a visual editor for the same local Markdown files; it does not independently synchronize or train agents.

## Feature cycle

1. **Planning:** The owner assigns a feature and its constraints. The planning agent examines relevant source code and documentation, proposes implementation details, interfaces, affected files, dependencies, risks and verification methods. The owner approves the implementation scope, including new files and directories.
2. **Branch preparation:** Verify the active Git branch and working tree status. Development shall occur on an owner-approved feature branch corresponding to the assigned task. If the branch is incorrect, follow the branch-handling rules in `AGENTS.md`.
3. **Implementation:** The implementation agent performs approved modifications and permitted software checks. Authorized changes may be staged and committed locally at meaningful development checkpoints. Unrelated changes shall not be included.
4. **Verification:** The verification agent independently examines the implementation against approved requirements, interfaces and expected behavior. Verification remains read-only with respect to source code and Git state. The owner determines whether corrections are required. No uncontrolled retry loops or automatic flashing.
5. **Owner validation:** The owner performs necessary hardware testing, reviews implementation details, and adds personal explanatory comments as desired. Any further implementation requires an explicitly assigned task.
6. **Documentation:** The documentation agent updates authorized implementation records and verification evidence. Documentation changes may be committed locally on the assigned feature branch. At an authorized completed milestone, produce one consolidated local development report.
7. **Acceptance and integration:** The owner reviews the completed feature and its associated changes, squash-merges the feature into `baseline`, commits the consolidated changes, and pushes approved tracked files to GitHub.

Agents shall not independently initiate subsequent development tasks, merge branches, or publish repository changes. Git operations remain subject to the permissions established in AGENTS.md.

See [root rules](../../AGENTS.md), [roles](../../agents/roles/INDEX.md), and [contract approval](../interfaces/contract-approval.md).
