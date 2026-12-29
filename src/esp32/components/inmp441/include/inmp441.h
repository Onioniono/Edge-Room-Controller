#pragma once

#include <stdbool.h>
#include <stdint.h>
#include "esp_err.h"

#define INMP441_SAMPLE_RATE_HZ 16000
#define INMP441_SLOT_INDEX 0
#define INMP441_FRAME_SLOTS 2

esp_err_t inmp441_init(uint32_t block_frames);
esp_err_t inmp441_deinit(void);
esp_err_t inmp441_set_enabled(bool enabled);
esp_err_t inmp441_read(int32_t *slots, uint32_t block_frames, uint32_t timeout_ms, bool *ready);
