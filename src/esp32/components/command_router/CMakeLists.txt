idf_component_register(
    SRCS "command_router.c"
    INCLUDE_DIRS "include"
    REQUIRES system_manager lighting_service environment_service audio_service speech_service
)