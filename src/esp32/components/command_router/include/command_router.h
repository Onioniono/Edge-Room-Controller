#pragma once

#include <stdbool.h>
#include "esp_err.h"

typedef enum {
    COMMAND_NONE = 0,
    COMMAND_MIC_MUTE = 1,
    COMMAND_LIGHT_ON = 2,
    COMMAND_LIGHT_OFF = 3
} command_id_t;

typedef struct {
    esp_err_t (*mute_microphone)(void);
    esp_err_t (*set_light)(bool on);
} command_targets_t;

esp_err_t command_router_dispatch(int id, const command_targets_t *targets);
