idf_component_register(
    SRCS "system_manager.c"
    INCLUDE_DIRS "include"
    REQUIRES i2c_bus bme280 environment_service ws2812 lighting_service
    PRIV_REQUIRES audio_service speech_service command_router
)