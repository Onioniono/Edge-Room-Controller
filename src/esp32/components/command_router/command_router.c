#include "command_router.h"

/************************* 
Purpose: 
Common command representation and dispatch
*************************/

esp_err_t command_router_dispatch(int id, const command_targets_t *targets) {
    if (!targets) {
        return ESP_ERR_INVALID_ARG;
    }
    switch (id) {
        case COMMAND_MIC_MUTE:
            return targets->mute_microphone ? targets->mute_microphone() : ESP_ERR_NOT_SUPPORTED;
        case COMMAND_LIGHT_ON:
        case COMMAND_LIGHT_OFF:
            return targets->set_light ? targets->set_light(id == COMMAND_LIGHT_ON) : ESP_ERR_NOT_SUPPORTED;
        default:
            return ESP_ERR_NOT_SUPPORTED;
    }
}
