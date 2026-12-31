#include "speech_service.h"

#include <stdatomic.h>
#include <stdlib.h>
#include <string.h>
#include "audio_service.h"
#include "command_router.h"
#include "esp_afe_sr_models.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_mn_models.h"
#include "esp_mn_speech_commands.h"
#include "esp_nsn_models.h"
#include "esp_partition.h"
#include "esp_process_sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "freertos/task.h"
#include "model_path.h"
#include "sdkconfig.h"
#include "spi_flash_mmap.h"

#define SPEECH_RATE_HZ 16000
#define MN_TIMEOUT_MS 6000
#define STALL_MS 1000
#define FEED_CORE 1
#define FETCH_CORE 0
#define NOVA_MODEL "wn10_heynova"
#define MUSE_MODEL "wn10_himuse"
#define INTERNAL_RAM (MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT)
#define EXTERNAL_RAM (MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT)

enum {
    STOP = 1 << 0,
    START_FEED = 1 << 1,
    START_FETCH = 1 << 2,
    FIRST_FRAME = 1 << 3,
    FEED_IDLE = 1 << 4,
    FETCH_IDLE = 1 << 5,
    BOTH_IDLE = FEED_IDLE | FETCH_IDLE
};

static const char *TAG = "SPEECH_SERVICE";
static StaticEventGroup_t state_storage;
static EventGroupHandle_t state;
static srmodel_list_t *models;
static const esp_mn_iface_t *mn;
static model_iface_data_t *mn_data;
static bool commands_allocated;
static atomic_int pending_command;
static const esp_nsn_iface_t *nsnet;
static esp_nsn_data_t *ns_data;
static const esp_afe_sr_iface_t *afe;
static esp_afe_sr_data_t *afe_data;
static int16_t *frame;
static size_t feed_samples;
static int fetch_samples;
static bool initialized;
static bool session_open;
static bool diagnostics_enabled;
static atomic_uint fed_samples;

static char *const required_models[] = {
    "nsnet4", "vadnet1_medium", NOVA_MODEL, MUSE_MODEL, "mn7_en", "fst"
};

static void log_memory(const char *phase) {
    ESP_LOGI(TAG, "%s bytes free/largest internal=%zu/%zu PSRAM=%zu/%zu", phase,
             heap_caps_get_free_size(INTERNAL_RAM), heap_caps_get_largest_free_block(INTERNAL_RAM),
             heap_caps_get_free_size(EXTERNAL_RAM), heap_caps_get_largest_free_block(EXTERNAL_RAM));
}

static esp_err_t check_model_partition(const esp_partition_t *part) {
    uint32_t count;
    esp_err_t err = esp_partition_read(part, 0, &count, sizeof(count));
    if (err != ESP_OK) {
        return err;
    }
    if (count != sizeof(required_models) / sizeof(required_models[0])) {
        ESP_LOGE(TAG, "Expected five models and fst. Check srmodels.bin");
        return ESP_ERR_INVALID_RESPONSE;
    }

    size_t offset = sizeof(count);
    for (uint32_t i = 0; i < count; ++i) {
        struct {
            char name[SRMODEL_STRING_LENGTH];
            uint32_t files;
        } entry;
        err = esp_partition_read(part, offset, &entry, sizeof(entry));
        if (err != ESP_OK) {
            return err;
        }
        offset += sizeof(entry);
        if (!entry.files || entry.files > 4) {
            return ESP_ERR_INVALID_SIZE;
        }
        for (uint32_t j = 0; j < entry.files; ++j) {
            struct {
                char name[SRMODEL_STRING_LENGTH];
                uint32_t start;
                uint32_t size;
            } file;
            err = esp_partition_read(part, offset, &file, sizeof(file));
            if (err != ESP_OK) {
                return err;
            }
            offset += sizeof(file);
            if (!memchr(file.name, 0, sizeof(file.name)) || !file.size ||
                file.start < offset || file.start >= part->size || file.size > part->size - file.start ||
                (strcmp(file.name, "_MODEL_INFO_") == 0 && file.size > 1024)) {
                return ESP_ERR_INVALID_SIZE;
            }
        }
    }
    size_t mapped = part->size + part->address % CONFIG_MMU_PAGE_SIZE;
    size_t pages = (mapped + CONFIG_MMU_PAGE_SIZE - 1) / CONFIG_MMU_PAGE_SIZE;
    if (pages > spi_flash_mmap_get_free_pages(SPI_FLASH_MMAP_DATA)) {
        ESP_LOGE(TAG, "Insufficient flash mapping pages for model partition");
        return ESP_ERR_NO_MEM;
    }
    return ESP_OK;
}

static esp_err_t configure_commands(void) {
    static const struct {
        command_id_t id;
        const char *text;
    } phrases[] = {
        { COMMAND_MIC_MUTE, "mute the microphone" },
        { COMMAND_MIC_MUTE, "turn off the microphone" },
        { COMMAND_LIGHT_ON, "turn on the light" },
        { COMMAND_LIGHT_OFF, "turn off the light" }
    };
    const size_t count = sizeof(phrases) / sizeof(phrases[0]);
    esp_err_t err = esp_mn_commands_alloc(mn, mn_data);
    if (err != ESP_OK) {
        return err;
    }
    commands_allocated = true;
    for (size_t i = 0; i < count; ++i) {
        err = esp_mn_commands_add(phrases[i].id, phrases[i].text);
        if (err != ESP_OK) {
            ESP_LOGE(TAG, "MultiNet phrase %u failed: %s", (unsigned)i, esp_err_to_name(err));
            return err;
        }
        const esp_mn_phrase_t *added = esp_mn_commands_get_from_index((int)i);
        if (!added || added->command_id != (int)phrases[i].id || !added->phonemes || !added->phonemes[0]) {
            ESP_LOGE(TAG, "Incomplete MultiNet phrase %u", (unsigned)i);
            return ESP_ERR_INVALID_RESPONSE;
        }
    }
    const esp_mn_error_t *errors = esp_mn_commands_update();
    if (errors) {
        ESP_LOGE(TAG, "MultiNet rejected %d phrases", errors->num);
        return ESP_ERR_INVALID_RESPONSE;
    }
    ESP_LOGI(TAG, "MultiNet English phrases=%u", (unsigned)count);
    return ESP_OK;
}

static esp_err_t load_models(void) {
    const esp_partition_t *part = esp_partition_find_first(ESP_PARTITION_TYPE_DATA,
                                                          ESP_PARTITION_SUBTYPE_ANY, "model");
    if (!part) {
        ESP_LOGE(TAG, "Missing model data partition");
        return ESP_ERR_NOT_FOUND;
    }
    esp_err_t err = check_model_partition(part);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Invalid model partition: %s", esp_err_to_name(err));
        return err;
    }

    models = esp_srmodel_init("model");
    if (!models) {
        return ESP_FAIL;
    }
    for (size_t i = 0; i < sizeof(required_models) / sizeof(required_models[0]); ++i) {
        if (esp_srmodel_exists(models, required_models[i]) < 0) {
            ESP_LOGE(TAG, "Missing model entry %s", required_models[i]);
            return ESP_ERR_NOT_FOUND;
        }
    }
    ESP_LOGI(TAG, "Mapped nsnet4 vadnet1_medium wn10_heynova wn10_himuse mn7_en fst");

    char *name = esp_srmodel_filter(models, "mn7_en", NULL);
    mn = esp_mn_handle_from_name(name);
    if (!mn || !mn->create || !mn->destroy || !mn->get_samp_rate || !mn->get_samp_chunksize ||
        !mn->check_speech_command || !mn->set_speech_commands || !mn->clean || !mn->detect || !mn->get_results) {
        return ESP_ERR_NOT_SUPPORTED;
    }
    mn_data = mn->create(name, MN_TIMEOUT_MS);
    if (!mn_data) {
        ESP_LOGE(TAG, "mn7_en creation failed");
        return ESP_FAIL;
    }
    if (mn->get_samp_rate(mn_data) != SPEECH_RATE_HZ || mn->get_samp_chunksize(mn_data) <= 0) {
        return ESP_ERR_INVALID_RESPONSE;
    }
    err = configure_commands();
    if (err != ESP_OK) {
        return err;
    }
    ESP_LOGI(TAG, "mn7_en initialized, chunk=%d", mn->get_samp_chunksize(mn_data));
    log_memory("MultiNet");
    return ESP_OK;
}

static void destroy_afe(void) {
    if (ns_data) {
        nsnet->destroy(ns_data);
        ns_data = NULL;
    }
    if (afe_data) {
        afe->destroy(afe_data);
        afe_data = NULL;
    }
    if (frame) {
        memset(frame, 0, feed_samples * sizeof(*frame));
        heap_caps_free(frame);
        frame = NULL;
    }
}

static esp_err_t create_afe(void) {
    char *ns_name = esp_srmodel_filter(models, "nsnet4", NULL);
    nsnet = ns_name ? esp_nsnet_handle_from_name(ns_name) : NULL;
    if (!nsnet || !nsnet->create || !nsnet->destroy || !nsnet->get_samp_rate ||
        !nsnet->get_samp_chunksize || !nsnet->process) {
        ESP_LOGE(TAG, "NSNet4 unavailable");
        return ESP_ERR_NOT_SUPPORTED;
    }

    afe_config_t *defaults = afe_config_init("M", models, AFE_TYPE_FD, AFE_MODE_LOW_COST);
    if (!defaults) {
        return ESP_ERR_NO_MEM;
    }
    afe_config_t config = *defaults;
    afe_config_t *cfg = &config;
    cfg->aec_init = false;
    cfg->se_init = false;
    cfg->agc_init = false;
    cfg->debug_init = false;
    cfg->output_playback_channel = false;
    cfg->vad_enable_channel_trigger = false;
    cfg->vad_mute_playback = false;
    cfg->mixer = AFE_MIXER_MODE_NONE;
    cfg->afe_linear_gain = 1.0f;
    cfg->memory_alloc_mode = AFE_MEMORY_ALLOC_MORE_PSRAM;
    cfg->ns_init = false;
    cfg->ns_model_name = NULL;
    cfg->vad_init = true;
    cfg->vad_model_name = esp_srmodel_filter(models, "vadnet1_medium", NULL);
    cfg->wakenet_init = true;
    cfg->wakenet_model_name = esp_srmodel_filter(models, NOVA_MODEL, NULL);
    cfg->wakenet_model_name_2 = esp_srmodel_filter(models, MUSE_MODEL, NULL);

    if (!afe_config_check(cfg) || cfg->afe_type != AFE_TYPE_FD ||
        cfg->pcm_config.mic_num != 1 || cfg->pcm_config.ref_num != 0 ||
        cfg->aec_init || cfg->se_init || cfg->agc_init || cfg->output_playback_channel ||
        cfg->ns_init || !cfg->vad_init || !cfg->vad_model_name || !cfg->wakenet_init ||
        !cfg->wakenet_model_name || !cfg->wakenet_model_name_2 ||
        strcmp(cfg->wakenet_model_name, NOVA_MODEL) != 0 || strcmp(cfg->wakenet_model_name_2, MUSE_MODEL) != 0 ||
        !esp_vadn_handle_from_name(cfg->vad_model_name) ||
        !esp_wn_handle_from_name(cfg->wakenet_model_name) || !esp_wn_handle_from_name(cfg->wakenet_model_name_2)) {
        ESP_LOGE(TAG, "AFE rejected the required single-mic configuration");
        afe_config_free(defaults);
        return ESP_ERR_NOT_SUPPORTED;
    }

    afe = esp_afe_handle_from_config(cfg);
    if (!afe || !afe->create_from_config || !afe->destroy || !afe->feed || !afe->fetch_with_delay ||
        !afe->get_samp_rate || !afe->get_feed_channel_num || !afe->get_fetch_channel_num ||
        !afe->get_feed_chunksize || !afe->get_fetch_chunksize || !afe->get_vadnet_threshold ||
        !afe->disable_wakenet || !afe->enable_wakenet) {
        afe_config_free(defaults);
        return ESP_ERR_NOT_SUPPORTED;
    }
    afe_data = afe->create_from_config(cfg);
    afe_config_free(defaults);
    if (!afe_data) {
        ESP_LOGE(TAG, "AFE creation failed");
        return ESP_FAIL;
    }

    if (afe->get_vadnet_threshold(afe_data) < 0) {
        ESP_LOGE(TAG, "VADNet unavailable, refusing fallback");
        destroy_afe();
        return ESP_ERR_NOT_SUPPORTED;
    }
    int input = afe->get_feed_chunksize(afe_data);
    fetch_samples = afe->get_fetch_chunksize(afe_data);
    if (afe->get_samp_rate(afe_data) != SPEECH_RATE_HZ ||
        afe->get_feed_channel_num(afe_data) != 1 || afe->get_fetch_channel_num(afe_data) != 1 ||
        input <= 0 || input > SPEECH_RATE_HZ || fetch_samples <= 0 || fetch_samples > SPEECH_RATE_HZ ||
        fetch_samples != mn->get_samp_chunksize(mn_data)) {
        ESP_LOGE(TAG, "Incompatible AFE and MultiNet formats");
        destroy_afe();
        return ESP_ERR_INVALID_SIZE;
    }
    ns_data = nsnet->create(ns_name);
    if (!ns_data) {
        ESP_LOGE(TAG, "NSNet4 creation failed");
        destroy_afe();
        return ESP_FAIL;
    }
    int chunk = nsnet->get_samp_chunksize(ns_data);
    if (nsnet->get_samp_rate(ns_data) != SPEECH_RATE_HZ || chunk != AUDIO_PCM_BLOCK_SAMPLES ||
        input % AUDIO_PCM_BLOCK_SAMPLES != 0) {
        ESP_LOGE(TAG, "Incompatible NSNet4 chunk=%d PCM=%d AFE=%d", chunk, AUDIO_PCM_BLOCK_SAMPLES, input);
        destroy_afe();
        return ESP_ERR_INVALID_SIZE;
    }
    feed_samples = (size_t)input;
    frame = heap_caps_aligned_alloc(16, feed_samples * sizeof(*frame), INTERNAL_RAM);
    if (!frame) {
        destroy_afe();
        return ESP_ERR_NO_MEM;
    }
    ESP_LOGI(TAG, "NSNet4 chunk=%d feed CPU%d fetch CPU%d", chunk, FEED_CORE, FETCH_CORE);
    ESP_LOGI(TAG, "AFE FD M 16000 Hz mono PCM16 feed=%d fetch=%d", input, fetch_samples);
    if (afe->print_pipeline) {
        afe->print_pipeline(afe_data);
    }
    log_memory("AFE");
    return ESP_OK;
}

bool speech_service_is_running(void) {
    return initialized && !(xEventGroupGetBits(state) & STOP);
}

int speech_service_take_command(void) {
    return atomic_exchange(&pending_command, COMMAND_NONE);
}

static void allow_idle(TickType_t *last_break) {
    if (xTaskGetTickCount() - *last_break >= pdMS_TO_TICKS(1000)) {
        vTaskDelay(1);
        *last_break = xTaskGetTickCount();
    }
}

static void feed_task(void *arg) {
    _Alignas(16) audio_pcm_block_t block;
    while (true) {
        xEventGroupWaitBits(state, START_FEED, pdTRUE, pdFALSE, portMAX_DELAY);
        size_t filled = 0;
        bool first = true;
        TickType_t last = xTaskGetTickCount();
        TickType_t last_break = last;
        while (speech_service_is_running()) {
            esp_err_t err = audio_service_read(&block, 50);
            if (!speech_service_is_running()) {
                break;
            }
            if (err == ESP_ERR_TIMEOUT && xTaskGetTickCount() - last < pdMS_TO_TICKS(STALL_MS)) {
                continue;
            }
            if (err != ESP_OK) {
                ESP_LOGE(TAG, "PCM read failed: %s", esp_err_to_name(err));
                xEventGroupSetBits(state, STOP);
                break;
            }
            last = xTaskGetTickCount();
            int status = nsnet->process(ns_data, block.samples, frame + filled);
            if (status != 0) {
                ESP_LOGE(TAG, "NSNet4 processing failed: %d", status);
                xEventGroupSetBits(state, STOP);
                break;
            }
            filled += AUDIO_PCM_BLOCK_SAMPLES;
            if (filled < feed_samples) {
                continue;
            }
            if (!speech_service_is_running()) {
                break;
            }
            if (afe->feed(afe_data, frame) <= 0) {
                ESP_LOGE(TAG, "AFE feed failed");
                xEventGroupSetBits(state, STOP);
                break;
            }
            if (diagnostics_enabled) {
                atomic_fetch_add_explicit(&fed_samples, (unsigned)filled, memory_order_relaxed);
            }
            filled = 0;
            if (first) {
                xEventGroupSetBits(state, FIRST_FRAME);
                first = false;
            }
            allow_idle(&last_break);
        }
        memset(&block, 0, sizeof(block));
        xEventGroupSetBits(state, FEED_IDLE);
    }
}

typedef struct {
    bool vad_known;
    vad_state_t vad;
    int last_wake_model;
    unsigned speech_starts;
    unsigned wake_count[2];
    bool listening;
    TickType_t window_start;
} detection_state_t;

static bool process_command(detection_state_t *session, int16_t *samples) {
    esp_mn_state_t status = ESP_MN_STATE_TIMEOUT;
    if (xTaskGetTickCount() - session->window_start < pdMS_TO_TICKS(MN_TIMEOUT_MS)) {
        status = mn->detect(mn_data, samples);
        if (xTaskGetTickCount() - session->window_start >= pdMS_TO_TICKS(MN_TIMEOUT_MS)) {
            status = ESP_MN_STATE_TIMEOUT;
        }
    }
    if (status == ESP_MN_STATE_DETECTING || !speech_service_is_running()) {
        return true;
    }

    int id = COMMAND_NONE;
    if (status == ESP_MN_STATE_DETECTED) {
        const esp_mn_results_t *results = mn->get_results(mn_data);
        if (!results || results->num < 0 || results->num > ESP_MN_RESULT_MAX_NUM) {
            ESP_LOGE(TAG, "Invalid MultiNet result");
            return false;
        }
        if (results->num > 0 && esp_mn_commands_get_string(results->command_id[0]) &&
            results->prob[0] >= 0.0f && results->prob[0] <= 1.0f) {
            id = results->command_id[0];
        } else {
            ESP_LOGW(TAG, "Rejected MultiNet result");
        }
    } else if (status == ESP_MN_STATE_TIMEOUT) {
        if (diagnostics_enabled) {
            ESP_LOGI(TAG, "Command timeout");
        }
    } else {
        ESP_LOGE(TAG, "Invalid MultiNet state %d", (int)status);
        return false;
    }

    mn->clean(mn_data);
    session->listening = false;
    int wake_enabled = afe->enable_wakenet(afe_data);
    if (wake_enabled != 1) {
        ESP_LOGE(TAG, "WakeNet restart failed: %d", wake_enabled);
        return false;
    }
    if (id != COMMAND_NONE && speech_service_is_running()) {
        if (diagnostics_enabled) {
            ESP_LOGI(TAG, "MultiNet command id=%d", id);
        }
        atomic_store(&pending_command, id);
    }
    return true;
}

static bool process_detections(detection_state_t *session, const afe_fetch_result_t *result) {
    if (result->vad_state != VAD_SILENCE && result->vad_state != VAD_SPEECH) {
        ESP_LOGE(TAG, "Invalid VAD state %d", (int)result->vad_state);
        return false;
    }

    int model = 0;
    switch (result->wakeup_state) {
        case WAKENET_NO_DETECT:
        case WAKENET_CHANNEL_VERIFIED:
            break;
        case WAKENET_DETECTED:
            model = result->wakenet_model_index;
            if ((model != 1 && model != 2) || result->wake_word_index < 1) {
                ESP_LOGE(TAG, "Invalid WakeNet model=%d word=%d", model, result->wake_word_index);
                return false;
            }
            break;
        default:
            ESP_LOGE(TAG, "Invalid WakeNet state %d", (int)result->wakeup_state);
            return false;
    }

    if (!session->vad_known || session->vad != result->vad_state) {
        session->vad_known = true;
        session->vad = result->vad_state;
        if (session->vad == VAD_SPEECH) {
            ++session->speech_starts;
        }
        if (diagnostics_enabled) {
            ESP_LOGI(TAG, "VAD %s", session->vad == VAD_SPEECH ? "speech" : "silence");
        }
    }

    bool wake = model != 0 && model != session->last_wake_model;
    session->last_wake_model = model;
    if (session->listening) {
        return process_command(session, result->data);
    }
    if (wake && atomic_load(&pending_command) == COMMAND_NONE) {
        int wake_enabled = afe->disable_wakenet(afe_data);
        if (wake_enabled != 0) {
            ESP_LOGE(TAG, "WakeNet pause failed: %d", wake_enabled);
            return false;
        }
        mn->clean(mn_data);
        session->window_start = xTaskGetTickCount();
        session->listening = true;
        ++session->wake_count[model - 1];
        if (diagnostics_enabled) {
            ESP_LOGI(TAG, "WakeNet %s model=%d word=%d", model == 1 ? "Nova" : "Muse",
                     model, result->wake_word_index);
            ESP_LOGI(TAG, "Listening for one command (%d ms)", MN_TIMEOUT_MS);
        }
    }
    return true;
}

static void fetch_task(void *arg) {
    while (true) {
        xEventGroupWaitBits(state, START_FETCH, pdTRUE, pdFALSE, portMAX_DELAY);
        EventBits_t bits = xEventGroupWaitBits(state, FIRST_FRAME | STOP, pdFALSE, pdFALSE, pdMS_TO_TICKS(STALL_MS));
        if (!(bits & (FIRST_FRAME | STOP))) {
            ESP_LOGE(TAG, "Timed out waiting for first AFE frame");
            xEventGroupSetBits(state, STOP);
        }
        TickType_t start = xTaskGetTickCount();
        TickType_t last = start;
        TickType_t last_break = start;
        detection_state_t session = {0};
        unsigned samples = 0;
        int peak = 0;
        bool first = true;
        while (speech_service_is_running()) {
            afe_fetch_result_t *result = afe->fetch_with_delay(afe_data, pdMS_TO_TICKS(100));
            if (!speech_service_is_running()) {
                break;
            }
            TickType_t now = xTaskGetTickCount();
            if (!result || result->ret_value == ESP_FAIL || !result->data || result->data_size <= 0) {
                if (now - last >= pdMS_TO_TICKS(STALL_MS)) {
                    ESP_LOGE(TAG, "AFE output stalled");
                    xEventGroupSetBits(state, STOP);
                    break;
                }
                vTaskDelay(1);
                continue;
            }
            if (result->data_size != fetch_samples * (int)sizeof(int16_t)) {
                ESP_LOGE(TAG, "Unexpected AFE output size %d", result->data_size);
                xEventGroupSetBits(state, STOP);
                break;
            }
            last = now;
            if (!process_detections(&session, result)) {
                xEventGroupSetBits(state, STOP);
                break;
            }
            if (!diagnostics_enabled) {
                allow_idle(&last_break);
                continue;
            }
            for (int i = 0; i < fetch_samples; ++i) {
                int magnitude = abs((int)result->data[i]);
                if (magnitude > peak) {
                    peak = magnitude;
                }
            }
            samples += fetch_samples;
            if (now - start >= pdMS_TO_TICKS(1000)) {
                unsigned fed = atomic_exchange_explicit(&fed_samples, 0, memory_order_relaxed);
                if (first) {
                    log_memory("Streaming");
                    first = false;
                }
                ESP_LOGI(TAG, "AFE samples=%u ms=%u peak=%d fed=%u", samples,
                         (unsigned)((now - start) * portTICK_PERIOD_MS), peak, fed);
                samples = 0;
                peak = 0;
                start = now;
            }
            allow_idle(&last_break);
        }
        if (session.listening) {
            mn->clean(mn_data);
        }
        if (diagnostics_enabled && session.vad_known) {
            ESP_LOGI(TAG, "Session speech_starts=%u Nova=%u Muse=%u",
                     session.speech_starts, session.wake_count[0], session.wake_count[1]);
        }
        xEventGroupSetBits(state, FETCH_IDLE);
    }
}

esp_err_t speech_service_init(bool diagnostics) {
    if (initialized) {
        return ESP_ERR_INVALID_STATE;
    }
#if CONFIG_FREERTOS_NUMBER_OF_CORES < 2
    ESP_LOGE(TAG, "Speech processing requires dual-core FreeRTOS");
    return ESP_ERR_NOT_SUPPORTED;
#endif
    check_chip_config();
    log_memory("Before ESP-SR");
#if !defined(CONFIG_PARTITION_TABLE_CUSTOM) || !defined(CONFIG_SPIRAM) || !defined(CONFIG_MODEL_IN_FLASH)
    ESP_LOGE(TAG, "Requires custom model partition, flash models and PSRAM");
    return ESP_ERR_NOT_SUPPORTED;
#endif
    if (!heap_caps_get_free_size(EXTERNAL_RAM)) {
        ESP_LOGE(TAG, "PSRAM heap unavailable");
        return ESP_ERR_NO_MEM;
    }
    esp_err_t err = load_models();
    if (err == ESP_OK) {
        err = create_afe();
    }
    if (err == ESP_OK) {
        state = xEventGroupCreateStatic(&state_storage);
        xEventGroupSetBits(state, STOP | BOTH_IDLE);
        TaskHandle_t feeder;
        if (xTaskCreatePinnedToCore(feed_task, "sr_feed", 8192, NULL, 5, &feeder, FEED_CORE) != pdPASS) {
            err = ESP_ERR_NO_MEM;
        } else if (xTaskCreatePinnedToCore(fetch_task, "sr_fetch", 8192, NULL, 5, NULL, FETCH_CORE) != pdPASS) {
            vTaskDelete(feeder);
            err = ESP_ERR_NO_MEM;
        }
    }
    if (err != ESP_OK) {
        log_memory("ESP-SR failure");
        destroy_afe();
        if (commands_allocated) {
            esp_mn_commands_free();
            commands_allocated = false;
        }
        if (mn_data) {
            mn->destroy(mn_data);
            mn_data = NULL;
        }
        if (models) {
            esp_srmodel_deinit(models);
            models = NULL;
        }
        return err;
    }
    diagnostics_enabled = diagnostics;
    initialized = true;
    log_memory("Ready (muted)");
    return ESP_OK;
}

esp_err_t speech_service_set_mute(bool mute) {
    if (!initialized) {
        return mute ? audio_service_set_mute(true) : ESP_ERR_INVALID_STATE;
    }
    if (mute) {
        xEventGroupSetBits(state, STOP);
        esp_err_t err = audio_service_set_mute(true);
        EventBits_t idle = xEventGroupWaitBits(state, BOTH_IDLE, pdFALSE, pdTRUE, pdMS_TO_TICKS(STALL_MS));
        if ((idle & BOTH_IDLE) != BOTH_IDLE) {
            ESP_LOGE(TAG, "Waiting for AFE workers to stop");
            return ESP_ERR_TIMEOUT;
        }
        atomic_store(&pending_command, COMMAND_NONE);
        if (session_open) {
            destroy_afe();
            session_open = false;
            log_memory("Muted");
        }
        return err;
    }

    if (session_open) {
        return speech_service_is_running() ? ESP_OK : ESP_ERR_INVALID_STATE;
    }
    if (!afe_data) {
        esp_err_t err = create_afe();
        if (err != ESP_OK) {
            return err;
        }
    }
    esp_err_t err = audio_service_set_mute(false);
    if (err == ESP_OK) {
        atomic_store(&pending_command, COMMAND_NONE);
        atomic_store_explicit(&fed_samples, 0, memory_order_relaxed);
        session_open = true;
        xEventGroupClearBits(state, STOP | BOTH_IDLE | FIRST_FRAME);
        xEventGroupSetBits(state, START_FEED | START_FETCH);
    }
    return err;
}
