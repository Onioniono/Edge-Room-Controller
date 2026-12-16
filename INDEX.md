# Edge-Room-Controller | Project index

The repository is the shared local project workspace for Windows Explorer, Obsidian, VS Code, Codex and Git. The official project name remains Edge-Room-Controller; no separate product name has been selected. This index is navigation, not an implementation authorization. Start with [AGENTS.md](AGENTS.md) for agent rules and [baseline requirements](docs/requirements/baseline.md) for the active product scope.

The active firmware is ESP32-S3 only. Current source and historical validation are distinguished from target requirements; consult the [current working tree](<docs/development/current-status.md>).

## Navigation

- [Agent instructions](agents/INDEX.md) — Roles and technical specializations.
- [Technical documentation](docs/INDEX.md) — Requirements, design, status, interfaces, testing and research.
- [Source](src/INDEX.md) — Active ESP-IDF firmware and inactive local directories.
- [Data](data/INDEX.md) — Audio, measurement and model storage boundaries.
- [Tools](tools/INDEX.md) — Project-specific utilities, if approved.

## Local-only areas

- `reports/`: owner-facing milestone reports and `outstanding-decisions.md`; not an agent knowledge source and not tracked by Git.
- `.obsidian/`: local vault configuration. `.git/`: Git-managed internals. Generated build and IDE files are governed by `.gitignore`.
- `src/raspberry_pi/` and `data/models/` may be empty locally; their presence is not approval to implement or download anything.

All organizational and technical Markdown outside the ignored reports area is intended to be tracked. Use relative standard Markdown links, not Obsidian-only syntax.
