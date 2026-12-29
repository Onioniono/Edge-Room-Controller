#pragma once

#include "esp_err.h"
#include "esp_log.h"
#include "stdbool.h"
#include <stdint.h>

#define AUDIO_PCM_BLOCK_SAMPLES 256

typedef struct {
    int16_t samples[AUDIO_PCM_BLOCK_SAMPLES];
} audio_pcm_block_t;

esp_err_t audio_service_init(void);     // Initialize auudio service resources
esp_err_t audio_service_start(void);    // Start audio service operations
esp_err_t audio_service_stop(void);     // Stop audio service operations

esp_err_t audio_service_read(audio_pcm_block_t *block, uint32_t timeout_ms);
esp_err_t audio_service_set_mute(bool mute);    // Enable/disable microphone