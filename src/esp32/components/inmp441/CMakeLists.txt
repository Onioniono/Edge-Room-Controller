idf_component_register(
    SRCS "inmp441.c"
    INCLUDE_DIRS "include"
    REQUIRES i2s_bus hardware_config esp_driver_i2s
)