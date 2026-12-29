#include "audio_service.h"
#include "esp_heap_caps.h" // Include ESP-IDF heap capabilities header for memory management
#include "inmp441.h"
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"
#include "freertos/task.h"

/************************* 
Purpose: 
Continuously acquire audio, manage application buffers, prepare samples, coordinate speech recognition
*************************/

#define AUDIO_RAW_FRAME_COUNT AUDIO_PCM_BLOCK_SAMPLES                                       // # of raw audio frames to acquire before processing
#define AUDIO_RAW_BUFFER_SIZE (AUDIO_RAW_FRAME_COUNT * INMP441_FRAME_SLOTS * sizeof(int32_t)) // Size of the raw audio buffer in bytes

static const char *TAG = "AUDIO_SERVICE";                               // Tag for logging
static int32_t *audio_raw_buffer = NULL;                                // Pointer to the raw audio buffer for storing acquired audio samples

static bool audio_initialized = false;                                  // Flag to indicate audio service initialization status
static bool audio_started = false;                                      // Flag to indicate audio service start status
static bool audio_muted = true;                                        // Flag to indicate microphone mute status

#define AUDIO_READ_TIMEOUT_MS 50
#define AUDIO_TASK_STACK_BYTES 4096
#define AUDIO_TASK_PRIORITY 6

_Static_assert(INMP441_SLOT_INDEX >= 0 && INMP441_SLOT_INDEX < INMP441_FRAME_SLOTS, "Invalid microphone slot");

static TaskHandle_t audio_task;
static StaticSemaphore_t control_lock_storage;
static StaticSemaphore_t control_done_storage;
static SemaphoreHandle_t control_lock;
static SemaphoreHandle_t control_done;
static esp_err_t control_result;

static audio_pcm_block_t pcm_block;
static uint8_t pcm_storage[sizeof(audio_pcm_block_t)];
static StaticQueue_t pcm_queue_storage;
static QueueHandle_t pcm_queue;

// ############################################################################################## //
// PRIVATE FUNCTIONS
// ############################################################################################## //
// ----------------------------------------
// Convert 24-bit audio to 16-bit PCM
/*
Description:
Convert INMP441 data into 16-bit PCM audio data for WakeNet/ESP-SR
Parameters:
- currently n/a
Returns:
- currently n/a
Notes:
- currently n/a
*/
// ----------------------------------------
static void audio_convert_samples(void) {
    for (size_t i = 0; i < AUDIO_RAW_FRAME_COUNT; ++i) {
        uint32_t slot = (uint32_t)audio_raw_buffer[i * INMP441_FRAME_SLOTS + INMP441_SLOT_INDEX];
        int32_t sample = slot >> 16;
        if (sample > INT16_MAX) {
            sample -= 65536;
        }
        pcm_block.samples[i] = (int16_t)sample;
    }
}

// ----------------------------------------
// Process Audio Samples
/*
Description:
Feed prepared audio into the processing pipeline for speech recognition
Parameters:
- currently n/a
Returns:
- currently n/a
Notes:
- currently n/a
*/
// ----------------------------------------
static void audio_process_samples(void) {
    audio_convert_samples();
    xQueueOverwrite(pcm_queue, &pcm_block);
}

static esp_err_t audio_disable(void) {
    esp_err_t err = inmp441_set_enabled(false);
    audio_muted = true;
    xQueueReset(pcm_queue);
    memset(pcm_storage, 0, sizeof(pcm_storage));
    memset(&pcm_block, 0, sizeof(pcm_block));
    memset(audio_raw_buffer, 0, AUDIO_RAW_BUFFER_SIZE);
    return err;
}

static esp_err_t audio_request_mute(bool mute) {
    if (!audio_started) {
        return ESP_ERR_INVALID_STATE;
    }
    xTaskNotify(audio_task, mute, eSetValueWithOverwrite);
    xSemaphoreTake(control_done, portMAX_DELAY);
    return control_result;
}

// ############################################################################################## //
// PUBLIC FUNCTIONS
// ############################################################################################## //
// ----------------------------------------
// Initialize Audio Service
/*
Description:
Initialize the audio subsystem and necessary resources for audio acquisition and processing
Parameters:
- None
Returns:
- ESP_OK if successful, or an appropriate error code if failed.
Notes:
- Does not have ESP-SR resources initialized yet; those will be initialized later when needed.
- Dynamically allocates memory for the raw audio buffer and initializes the I2S bus for audio acquisition.
- If initialization fails, it cleans up any allocated resources to prevent memory leaks.
*/
// ----------------------------------------
esp_err_t audio_service_init(void) {
    // Prevent repreated initialization
    if (audio_initialized) {
        return ESP_ERR_INVALID_STATE;
    }
    // Initialize I2S RX Peripheral & DMA
    esp_err_t err = inmp441_init(AUDIO_RAW_FRAME_COUNT);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize I2S bus: %s", esp_err_to_name(err));
        return err;
    }
    // Allocate memory (dynamically)for raw incoming audio samples
    audio_raw_buffer = heap_caps_malloc(AUDIO_RAW_BUFFER_SIZE, MALLOC_CAP_8BIT);
    if (audio_raw_buffer == NULL) {
        ESP_LOGE(TAG, "Failed to allocate audio buffer");
        ESP_ERROR_CHECK_WITHOUT_ABORT(inmp441_deinit()); // Clean up I2S bus if memory allocation fails
        return ESP_ERR_NO_MEM;
    }
    
    // ESP-SR Processing resources WIP and will be initialized later.

    // Initialize audio service state flags
    control_lock = xSemaphoreCreateMutexStatic(&control_lock_storage);
    control_done = xSemaphoreCreateBinaryStatic(&control_done_storage);
    pcm_queue = xQueueCreateStatic(1, sizeof(pcm_block), pcm_storage, &pcm_queue_storage);
    audio_muted = true;
    audio_started = false;
    audio_initialized = true; // Flag audio service as initialized

    ESP_LOGI(TAG, "Audio Service Initialized");
    return ESP_OK;
}

// ----------------------------------------
// Stop Audio Service
/*
Description:
Stop audio processing and release resources when needed
Parameters:
- currently n/a
Returns:
- currently n/a
Notes:
- currently n/a
*/
// ----------------------------------------
esp_err_t audio_service_stop(void) {
    // Stop audio service operations here
    if (!audio_initialized) {
        return ESP_ERR_INVALID_STATE;
    }
    xSemaphoreTake(control_lock, portMAX_DELAY);
    esp_err_t err = audio_request_mute(true);
    if (err == ESP_OK) {
        audio_started = false;
    }
    xSemaphoreGive(control_lock);
    return err;
}

// ----------------------------------------
// Enable or disable microphone processing
/*
Description:
Enable/disable microphone processing logically, without physically disconnecting the microphone
Parameters:
- currently n/a
Returns:
- currently n/a
Notes:
- currently n/a
*/
// ----------------------------------------
esp_err_t audio_service_set_mute(bool mute) {
    // Enable/disable microphone here
    if (!audio_initialized) {
        return ESP_ERR_INVALID_STATE;
    }
    xSemaphoreTake(control_lock, portMAX_DELAY);
    esp_err_t err = audio_request_mute(mute);
    xSemaphoreGive(control_lock);
    return err;
}

esp_err_t audio_service_read(audio_pcm_block_t *block, uint32_t timeout_ms) {
    if (block == NULL) {
        return ESP_ERR_INVALID_ARG;
    }
    if (!audio_initialized) {
        return ESP_ERR_INVALID_STATE;
    }
    return xQueueReceive(pcm_queue, block, pdMS_TO_TICKS(timeout_ms)) == pdTRUE
        ? ESP_OK : ESP_ERR_TIMEOUT;
}

// ############################################################################################## //
// RTOS FUNCTIONS
// ############################################################################################## //
// ----------------------------------------
// Create Audio Service Task
/*
Description:
Create the RTOS task for audio acquisition and processing using private functions
Parameters:
- currently n/a
Returns:
- currently n/a
Notes:
- currently n/a
*/
// ----------------------------------------
static void audio_service_task(void *arg) {
    bool ready = false;
    while (true) {
        uint32_t mute;
        if (xTaskNotifyWait(0, UINT32_MAX, &mute, audio_muted ? portMAX_DELAY : 0) == pdTRUE) {
            if (mute) {
                ready = false;
                control_result = audio_disable();
            } else {
                control_result = audio_muted ? inmp441_set_enabled(true) : ESP_OK;
                audio_muted = control_result != ESP_OK;
            }
            xSemaphoreGive(control_done);
            continue;
        }

        if (audio_muted) {
            continue;
        }
        if (ready) {
            audio_process_samples();
            ready = false;
            continue;
        }

        esp_err_t err = inmp441_read(audio_raw_buffer, AUDIO_RAW_FRAME_COUNT, AUDIO_READ_TIMEOUT_MS, &ready);
        if (err != ESP_OK) {
            ready = false;
            esp_err_t disable_err = audio_disable();
            ESP_LOGE(TAG, "Capture stopped, read=%s, disable=%s",
                     esp_err_to_name(err), esp_err_to_name(disable_err));
        }
    }
}

// ----------------------------------------
// Start Audio Service
/*
Description:
Start the audio-processing task
Parameters:
- currently n/a
Returns:
- currently n/a
Notes:
- currently n/a
*/
// ----------------------------------------
esp_err_t audio_service_start(void) {
    // Start audio service operations here
    if (!audio_initialized) {
        return ESP_ERR_INVALID_STATE;
    }
    xSemaphoreTake(control_lock, portMAX_DELAY);
    esp_err_t err = ESP_OK;
    if (audio_started) {
        err = ESP_ERR_INVALID_STATE;
    } else if (audio_task == NULL &&
               xTaskCreate(audio_service_task, "audio", AUDIO_TASK_STACK_BYTES, NULL,
                           AUDIO_TASK_PRIORITY, &audio_task) != pdPASS) {
        err = ESP_ERR_NO_MEM;
    } else {
        audio_started = true;
    }
    xSemaphoreGive(control_lock);
    return err;
}