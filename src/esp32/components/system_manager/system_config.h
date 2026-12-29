#pragma once

// Components
#define ENABLE_I2S_BUS 1
#define ENABLE_I2C_BUS 0
#define ENABLE_BME280 0
#define ENABLE_WS2812E 0

// Test Cases
#define TEST_BME280 0
#define TEST_WS2812 0
#define TEST_AUDIO_SERVICE 1
#define TEST_LIGHTING_SERVICE 0
#define TEST_INMP441 0

#if TEST_AUDIO_SERVICE && !ENABLE_I2S_BUS
#error "The audio service test requires ENABLE_I2S_BUS"
#endif