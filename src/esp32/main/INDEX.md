# Application entry

[main.c](main.c): `app_main()` calls system manager init, start and one-shot test via `ESP_ERROR_CHECK`. [CMakeLists.txt](CMakeLists.txt) declares the manager dependency. Keep startup coordination in the manager; see [component index](../components/INDEX.md) and [architecture](../../../docs/architecture.md). Archived feature/test flags are disabled; inspect actual [system_config.h](../components/system_manager/system_config.h) before assuming a path runs.
