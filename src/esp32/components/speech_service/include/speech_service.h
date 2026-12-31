#pragma once

#include <stdbool.h>
#include "esp_err.h"

esp_err_t speech_service_init(bool diagnostics);
esp_err_t speech_service_set_mute(bool mute);
bool speech_service_is_running(void);
int speech_service_take_command(void);
