# Application entry

[main.c](main.c) calls `system_manager_init()`, `system_manager_start()` and `system_manager_test()` through `ESP_ERROR_CHECK`. [CMake](CMakeLists.txt) declares the manager dependency. The [manager](../components/system_manager/system_manager.c) coordinates startup.
