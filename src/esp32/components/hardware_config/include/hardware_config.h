#pragma once
#include "driver/gpio.h"


/************************* 
Purpose: 
This header file defines the hardware configuration for the Edge Room Controller, including GPIO pin assignments for various
peripherals. The configuration is intended to be used across the project to ensure consistent hardware access.
*************************/

// INMP441 - I2S - Microphone
#define I2S_BCLK_GPIO GPIO_NUM_4
#define I2S_WS_GPIO GPIO_NUM_5
#define I2S_SD_GPIO GPIO_NUM_6

// WS2812B - RGB LED
#define LED_DATA_GPIO GPIO_NUM_7

// BME280 - I2C - Environmental Sensor
/*
Breakout Board Pinout from top to bottom:
VCC, GND, SCL, SDA, CS, SDO
*/
#define I2C_SDA_GPIO GPIO_NUM_8
#define I2C_SCL_GPIO GPIO_NUM_9

// Manual Controls - Toggle Switches
#define MIC_MUTE_GPIO GPIO_NUM_10
#define CLOUD_ENABLE_GPIO GPIO_NUM_11