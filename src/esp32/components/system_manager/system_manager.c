#include "system_manager.h"
#include "system_config.h"

#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

#include "i2c_bus.h"
#include "bme280.h"
#include "environment_service.h"
#include "ws2812.h"
#include "lighting_service.h"
#include "audio_service.h"
#include "speech_service.h"
#include "command_router.h"

#if TEST_AUDIO_SERVICE || TEST_SPEECH_SERVICE
#include <unistd.h>
#endif

/************************* 
Purpose: 
Initialize and manage system-wide services.
- System lifecycle, operating state, privacy, and coordination
*************************/

static const char *TAG = "SYSTEM_MANAGER";  // Tag for logging
static QueueHandle_t system_queue = NULL;     // Private Queue Handle
#if ENABLE_SPEECH_SERVICE
#define SYSTEM_MANAGER_TASK_STACK_SIZE 12288
#else
#define SYSTEM_MANAGER_TASK_STACK_SIZE 3072
#endif
#define SYSTEM_MANAGER_TASK_PRIORITY 3

// Struct used for storing messaged events/commands
typedef struct {
    system_event_type_t type;

    // Event values
    bool state;
} system_event_t;

// Struct for storing most recent remembered conditions
typedef struct {
    bool microphone_muted;
    bool cloud_enabled;
} system_state_t;
static system_state_t system_state = { .microphone_muted = true };

#if TEST_AUDIO_SERVICE || TEST_SPEECH_SERVICE
static QueueHandle_t audio_test_state;
#endif

// ############################################################################################## //
// RTOS FUNCTIONS
// ############################################################################################## //

#if ENABLE_SPEECH_SERVICE
static esp_err_t mute_microphone(void) {
    esp_err_t err = speech_service_set_mute(true);
    if (err == ESP_OK) {
        system_state.microphone_muted = true;
    }
    return err;
}

#if ENABLE_WS2812E
static esp_err_t set_light(bool on) {
    esp_err_t err = on ? lighting_set_mode(LIGHTING_MODE_IDLE) : lighting_off();
    if (err == ESP_OK) {
        ESP_LOGI(TAG, "Light %s queued", on ? "on" : "off");
    }
    return err;
}
#endif

static void dispatch_speech_command(void) {
    static const command_targets_t targets = {
        .mute_microphone = mute_microphone,
        #if ENABLE_WS2812E
            .set_light = set_light,
        #endif
    };
    int id = speech_service_take_command();
    if (id == COMMAND_NONE || !speech_service_is_running()) {
        return;
    }
    esp_err_t err = command_router_dispatch(id, &targets);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Command %d failed: %s", id, esp_err_to_name(err));
    } else if (system_state.microphone_muted) {
        ESP_LOGI(TAG, "Microphone muted by voice");
    }
}
#endif

static void system_manager_task(void *arg) {
    system_event_t event;
    #if ENABLE_SPEECH_SERVICE
        esp_err_t speech_err = speech_service_init(TEST_SPEECH_SERVICE);
        #if TEST_SPEECH_SERVICE
            bool ready = speech_err == ESP_OK;
            xQueueOverwrite(audio_test_state, &ready);
        #endif
        if (speech_err != ESP_OK) {
            ESP_LOGE(TAG, "Speech unavailable, microphone stays muted: %s", esp_err_to_name(speech_err));
        }
    #endif

    while (1) {
        // Wait until a component/subsystem reports an event
        TickType_t wait = portMAX_DELAY;
        #if ENABLE_SPEECH_SERVICE
            if (!system_state.microphone_muted && !speech_service_is_running()) {
                esp_err_t err = mute_microphone();
                if (err == ESP_OK) {
                    ESP_LOGW(TAG, "Microphone muted after speech fault");
                } else {
                    ESP_LOGE(TAG, "Speech shutdown failed: %s", esp_err_to_name(err));
                }
            }
            if (!system_state.microphone_muted) {
                wait = pdMS_TO_TICKS(100);
            }
        #endif
        if (xQueueReceive(system_queue, &event, wait) == pdTRUE) {
            switch (event.type) {
                // Microphone Mute
                case SYSTEM_EVENT_MIC_MUTE_CHANGED:
                    #if ENABLE_I2S_BUS
                        {
                            #if ENABLE_SPEECH_SERVICE
                                esp_err_t err = speech_service_set_mute(event.state);
                            #else
                                esp_err_t err = audio_service_set_mute(event.state);
                            #endif
                            if (err != ESP_OK) {
                                ESP_LOGE(TAG, "Microphone state change failed: %s", esp_err_to_name(err));
                                #if TEST_AUDIO_SERVICE
                                    xQueueOverwrite(audio_test_state, &system_state.microphone_muted);
                                #endif
                                break;
                            }
                        }
                        ESP_LOGI(TAG, "Microphone %s", event.state ? "muted" : "enabled");
                    #endif
                    system_state.microphone_muted = event.state;
                    #if TEST_AUDIO_SERVICE
                        xQueueOverwrite(audio_test_state, &event.state);
                    #endif
                    if (event.state) {
                        // Insert muted lighting behavior
                        // Later notify audio service (when created)
                    } else {
                        // Restore normal behavior
                    }
                    break;
                // Cloud Enabled
                case SYSTEM_EVENT_CLOUD_ENABLE_CHANGED:
                    system_state.cloud_enabled = event.state;
                    if (event.state) {
                        // Cloud access enabled
                    } else {
                        // Enter local-only behavior
                    }
                    break;
                // default
                default:
                    ESP_LOGE(TAG, "Unknown Command Received");
                    break;
            }
        }
        #if ENABLE_SPEECH_SERVICE
            if (!system_state.microphone_muted) {
                dispatch_speech_command();
            }
        #endif
    }
}

// ############################################################################################## //
// PUBLIC FUNCTIONS
// ############################################################################################## //

// ------------------------------
// System Manager Initialization Function
/*
Description:
This function initializes the system manager.
Parameters:
- None
Returns:
- ESP_OK on success, or an appropriate error code on failure.
Notes:
- The function uses ESP_ERROR_CHECK to ensure that each initialization step is successful.
- If any initialization step fails, the function will log the error and return the corresponding error code
*/
// ------------------------------
esp_err_t system_manager_init(void)
{
    // Initialize system manager resources here
    ESP_LOGI(TAG, "Initializing system manager...");
    
    // Initialize the I2C bus
    #if ENABLE_I2C_BUS
        ESP_ERROR_CHECK(i2c_bus_init());
    #endif
    
    // Initialize the BME280 sensor if enabled
    #if ENABLE_BME280
        ESP_ERROR_CHECK(bme280_init());
    #endif
    
    // Initialize Light WS2812B if enabled
    #if ENABLE_WS2812E
        ESP_ERROR_CHECK(ws2812_init());
    #endif

    // Initialize the I2S bus
    #if ENABLE_I2S_BUS
        ESP_ERROR_CHECK(audio_service_init());
    #endif

    // Return ESP_OK to indicate successful initialization
    return ESP_OK;
}

// ------------------------------
// System Manager Start Function
/*
Description:
This function starts the system manager operations.
Parameters:
- None
Returns:
- ESP_OK on success, or an appropriate error code on failure.
Notes:
- Creates a queue system as an intermediary between different service interactions.
- The function uses ESP_ERROR_CHECK to ensure that each start step is successful.
- If any start step fails, the function will log the error and return the corresponding error code.
*/
// ------------------------------
esp_err_t system_manager_start(void)
{
    // Start system manager operations here
    ESP_LOGI(TAG, "Starting system manager...");

    #if ENABLE_I2S_BUS
        ESP_ERROR_CHECK(audio_service_start());
    #endif

    // Create system manager queue
    system_queue = xQueueCreate(8, sizeof(system_event_t));
    if (system_queue == NULL) {
        ESP_LOGE(TAG, "Failed to create system queue");
        return ESP_ERR_NO_MEM;
    }
    #if TEST_AUDIO_SERVICE || TEST_SPEECH_SERVICE
        static StaticQueue_t state_queue;
        static uint8_t state_storage[sizeof(bool)];
        audio_test_state = xQueueCreateStatic(1, sizeof(bool), state_storage, &state_queue);
    #endif

        // Create system manager RTOS task
    BaseType_t result = xTaskCreate(system_manager_task, "system task", SYSTEM_MANAGER_TASK_STACK_SIZE, NULL, SYSTEM_MANAGER_TASK_PRIORITY, NULL);
        // Validate Task Creation
    if (result != pdPASS) {
        return ESP_FAIL;
    }

    // Start the environment service if BME280 is enabled
    #if ENABLE_BME280
        ESP_ERROR_CHECK(environment_service_start());
    #endif

    // Start lighting service if WS2812E is enabled
    #if ENABLE_WS2812E
        ESP_ERROR_CHECK(lighting_service_start());
    #endif

    // Return ESP_OK to indicate successful start
    return ESP_OK;
}

// ------------------------------
// System Manager One-Shot Test Function
/*
Description:
This function performs a one-shot test of the system manager.
Parameters:
- None
Returns:
- ESP_OK on success, or an appropriate error code on failure.
Notes:
- Can be commented out if not needed.
- Only used for testing purposes to verify that the system manager and its components are functioning correctly.
*/
// ------------------------------
esp_err_t system_manager_test(void) {
    // Start system manager operations here
    ESP_LOGI(TAG, "Starting system one-shot test(s)...");
    
    // BME280 sensor test
    #if TEST_BME280
        bme280_data_t sensor_data;
        ESP_ERROR_CHECK(bme280_read(&sensor_data));
        ESP_LOGI(TAG, "BME280 Readings - Temperature: %.2f C, Pressure: %.2f hPa, Humidity: %.2f %%", 
                sensor_data.temperature_c, sensor_data.pressure_hpa, sensor_data.humidity_percent);
    #endif

    // WS2812E LED test
    #if TEST_WS2812
        ESP_ERROR_CHECK(ws2812_set_pixel(0,255,0,0));   // First LED Red
        ESP_ERROR_CHECK(ws2812_show());
        vTaskDelay(pdMS_TO_TICKS(1000));    // delay for observation

        ESP_ERROR_CHECK(ws2812_set_pixel(0,0,255,0));   // First LED Green
        ESP_ERROR_CHECK(ws2812_show());
        vTaskDelay(pdMS_TO_TICKS(1000));    // delay

        ESP_ERROR_CHECK(ws2812_set_pixel(0,0,0,255));   // First LED Blue
        ESP_ERROR_CHECK(ws2812_show());
        vTaskDelay(pdMS_TO_TICKS(1000));    // delay

        ESP_ERROR_CHECK(ws2812_clear());    // All LED off
        ESP_ERROR_CHECK(ws2812_show());

        ESP_ERROR_CHECK(ws2812_set_pixel(0,128,0,255));     // Purple
        ESP_ERROR_CHECK(ws2812_set_pixel(1,255,80,0));      // Orange
        ESP_ERROR_CHECK(ws2812_set_pixel(2,0,255,255));     // Cyan
        ESP_ERROR_CHECK(ws2812_show());
        vTaskDelay(pdMS_TO_TICKS(10000));

        ESP_ERROR_CHECK(ws2812_clear());    // All LED off
        ESP_ERROR_CHECK(ws2812_show());
    #endif

    // lighting_service test
    #if TEST_LIGHTING_SERVICE
            lighting_set_color(128, 0, 255);    // purple base
            vTaskDelay(pdMS_TO_TICKS(3000));
            lighting_set_brightness(10);        // dim LED
            vTaskDelay(pdMS_TO_TICKS(3000));
            lighting_set_mode(LIGHTING_MODE_ERROR);
            vTaskDelay(pdMS_TO_TICKS(3000));
            lighting_set_mode(LIGHTING_MODE_PROCESSING);
            vTaskDelay(pdMS_TO_TICKS(3000));
            lighting_set_mode(LIGHTING_MODE_IDLE);
            vTaskDelay(pdMS_TO_TICKS(3000));
            lighting_set_mode(LIGHTING_MODE_LISTENING);
            vTaskDelay(pdMS_TO_TICKS(3000));
            lighting_override_begin(LIGHTING_MODE_IDLE);
            vTaskDelay(pdMS_TO_TICKS(3000));
            lighting_override_end();
            lighting_off();
    #endif

    #if TEST_SPEECH_SERVICE
        bool ready;
        if (xQueueReceive(audio_test_state, &ready, pdMS_TO_TICKS(15000)) != pdTRUE || !ready) {
            ESP_LOGE(TAG, "Speech test unavailable. Check ESP-SR startup logs.");
            return ESP_OK;
        }
        ESP_LOGI(TAG, "Stage 3 starts muted. Press e to enable or m to mute.");
        ESP_LOGI(TAG, "Try a command without a wake. Expect no action.");
        ESP_LOGI(TAG, "Say 'Hey Nova' or 'Hey Muse' before each command. Wait for Listening.");
        ESP_LOGI(TAG, "Stay quiet once to check timeout, then wake again.");
        #if ENABLE_WS2812E
            ESP_LOGI(TAG, "'Turn on the light' for purple, then wake again for 'Turn off the light'.");
        #endif
        ESP_LOGI(TAG, "Try 'Mute the microphone' and 'Turn off the microphone'. Press e between tests.");
        while (true) {
            char key;
            if (read(STDIN_FILENO, &key, 1) == 1 && (key == 'e' || key == 'm')) {
                ESP_ERROR_CHECK_WITHOUT_ABORT(system_manager_send_event(SYSTEM_EVENT_MIC_MUTE_CHANGED, key == 'm'));
            }
            vTaskDelay(pdMS_TO_TICKS(50));
        }
    #endif

    #if TEST_AUDIO_SERVICE
        ESP_LOGI(TAG, "Audio test starts muted. Press e to enable or m to mute.");
        static audio_pcm_block_t block;
        bool muted = true;
        bool awaiting_state = false;
        while (true) {
            TickType_t start = xTaskGetTickCount();
            unsigned count = 0;
            int minimum = INT16_MAX;
            int maximum = INT16_MIN;
            block = (audio_pcm_block_t){0};

            while (true) {
                TickType_t wait = muted ? pdMS_TO_TICKS(50) : 0;
                if (xQueueReceive(audio_test_state, &muted, awaiting_state ? portMAX_DELAY : wait) == pdTRUE) {
                    awaiting_state = false;
                    if (muted && audio_service_read(&block, 0) != ESP_ERR_TIMEOUT) {
                        ESP_LOGE(TAG, "PCM queue check failed after mute");
                    }
                    break;
                }

                char key;
                if (read(STDIN_FILENO, &key, 1) == 1 && (key == 'e' || key == 'm')) {
                    esp_err_t err = system_manager_send_event(SYSTEM_EVENT_MIC_MUTE_CHANGED, key == 'm');
                    awaiting_state = err == ESP_OK;
                    ESP_ERROR_CHECK_WITHOUT_ABORT(err);
                    continue;
                }
                if (muted) {
                    continue;
                }

                if (audio_service_read(&block, 50) == ESP_OK) {
                    for (size_t i = 0; i < AUDIO_PCM_BLOCK_SAMPLES; ++i) {
                        int sample = block.samples[i];
                        if (sample < minimum) {
                            minimum = sample;
                        }
                        if (sample > maximum) {
                            maximum = sample;
                        }
                    }
                    count += AUDIO_PCM_BLOCK_SAMPLES;
                }

                TickType_t elapsed = xTaskGetTickCount() - start;
                if (elapsed >= pdMS_TO_TICKS(1000)) {
                    if (count == 0) {
                        ESP_LOGE(TAG, "No PCM received, muting microphone");
                        esp_err_t err = system_manager_send_event(SYSTEM_EVENT_MIC_MUTE_CHANGED, true);
                        awaiting_state = err == ESP_OK;
                        ESP_ERROR_CHECK_WITHOUT_ABORT(err);
                    } else {
                        ESP_LOGI(TAG, "PCM samples=%u ms=%u min=%d max=%d", count,
                                 (unsigned)(elapsed * portTICK_PERIOD_MS), minimum, maximum);
                    }
                    break;
                }
            }
        }
    #endif

   return ESP_OK; // Placeholder return value for testing purposes
}

esp_err_t system_manager_send_event(system_event_type_t type, bool state) {
    // Verify Queue Exists
    if (system_queue == NULL) {
        return ESP_ERR_INVALID_STATE;
    }

    // Create event message
    system_event_t event = {
        .type = type,
        .state = state
    };

    // Send the event to the system-manager queue
    if (xQueueSend(system_queue, &event, pdMS_TO_TICKS(100)) != pdTRUE) {
        return ESP_ERR_TIMEOUT;
    }
    return ESP_OK;
}