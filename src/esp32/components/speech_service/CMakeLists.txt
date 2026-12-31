idf_component_register(
    SRCS "speech_service.c"
    INCLUDE_DIRS "include"
    PRIV_REQUIRES audio_service command_router espressif__esp-sr esp_partition spi_flash
)