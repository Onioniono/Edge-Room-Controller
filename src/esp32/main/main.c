#include <stdio.h>
#include "esp_err.h"
#include "system_manager.h"

/************************* 
Purpose: 
This file serves as the entry point for the application. It initializes and starts the system manager, which in turn initializes and starts various system services and components.
*************************/

void app_main(void)
{
    ESP_ERROR_CHECK(system_manager_init());     // Initialize the system manager and its components
    ESP_ERROR_CHECK(system_manager_start());    // Start the system manager operations, which may include starting various services and components
    ESP_ERROR_CHECK(system_manager_test());     // Perform a one-shot test of the system manager (Can be commented out if not needed)
}