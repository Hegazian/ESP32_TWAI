#include "twai_driver.h"
#include "twai_config.h"
#include "esp_log.h"

static const char *TAG = "TWAI_DRIVER";

esp_err_t twai_app_init(void)
{
    ESP_LOGI(TAG, "Initializing TWAI driver...");
    
    twai_general_config_t g_config = TWAI_GENERAL_CONFIG;
    twai_timing_config_t t_config = TWAI_TIMING_CONFIG;
    twai_filter_config_t f_config = TWAI_FILTER_CONFIG;
    
    if (twai_driver_install(&g_config, &t_config, &f_config) == ESP_OK) {
        ESP_LOGI(TAG, "Driver installed successfully");
    } else {
        ESP_LOGE(TAG, "Failed to install driver");
        return ESP_FAIL;
    }
    
    if (twai_start() == ESP_OK) {
        ESP_LOGI(TAG, "Driver started successfully");
        return ESP_OK;
    } else {
        ESP_LOGE(TAG, "Failed to start driver");
        return ESP_FAIL;
    }
}
