#pragma once

// Components
#define ENABLE_I2S_BUS 1
#define ENABLE_SPEECH_SERVICE 1
#define ENABLE_I2C_BUS 0
#define ENABLE_BME280 0
#define ENABLE_WS2812E 1

// Test Cases
#define TEST_BME280 0
#define TEST_WS2812 0
#define TEST_AUDIO_SERVICE 0
#define TEST_SPEECH_SERVICE 1
#define TEST_LIGHTING_SERVICE 0

#if ENABLE_SPEECH_SERVICE && !ENABLE_I2S_BUS
#error "Speech processing requires ENABLE_I2S_BUS"
#endif

#if TEST_SPEECH_SERVICE && !ENABLE_SPEECH_SERVICE
#error "The speech test requires ENABLE_SPEECH_SERVICE"
#endif

#if TEST_AUDIO_SERVICE && ENABLE_SPEECH_SERVICE
#error "The raw audio test and speech service cannot share the PCM queue"
#endif

#if TEST_AUDIO_SERVICE && !ENABLE_I2S_BUS
#error "The audio service test requires ENABLE_I2S_BUS"
#endif