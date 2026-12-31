#include "inmp441.h"
#include "i2s_bus.h"

/************************* 
Purpose: 
This file contains the implementation of functions to interface with the INMP441 microphone over I2S.
*************************/

#define INMP441_STARTUP_FRAMES ((1U << 18) / 64U)

static uint32_t frames_per_block;
static uint32_t startup_frames;

esp_err_t inmp441_init(uint32_t block_frames) {
    if (block_frames == 0 || INMP441_STARTUP_FRAMES % block_frames != 0) {
        return ESP_ERR_INVALID_ARG;
    }

    esp_err_t err = i2s_bus_init(INMP441_SAMPLE_RATE_HZ, block_frames);
    if (err == ESP_OK) {
        frames_per_block = block_frames;
    }
    return err;
}

esp_err_t inmp441_deinit(void) {
    esp_err_t err = i2s_bus_deinit();
    if (err == ESP_OK) {
        frames_per_block = 0;
        startup_frames = 0;
    }
    return err;
}

esp_err_t inmp441_set_enabled(bool enabled) {
    esp_err_t err = enabled ? i2s_bus_enable() : i2s_bus_disable();
    if (err == ESP_OK) {
        startup_frames = enabled ? INMP441_STARTUP_FRAMES : 0;
    }
    return err;
}

esp_err_t inmp441_read(int32_t *slots, uint32_t block_frames, uint32_t timeout_ms, bool *ready) {
    if (slots == NULL || ready == NULL || block_frames == 0 || block_frames != frames_per_block) {
        return ESP_ERR_INVALID_ARG;
    }
    *ready = false;
    size_t bytes = block_frames * INMP441_FRAME_SLOTS * sizeof(*slots);
    size_t received = 0;
    esp_err_t err = i2s_bus_read(slots, bytes, &received, timeout_ms);
    if (err != ESP_OK) {
        return err;
    }
    if (received != bytes) {
        return ESP_ERR_INVALID_SIZE;
    }
    if (startup_frames != 0) {
        startup_frames -= block_frames;
    } else {
        *ready = true;
    }
    return ESP_OK;
}
