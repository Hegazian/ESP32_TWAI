#include "esp_log.h"
#include "esp_event.h"
#include "twai_driver.h"
#include "dbc_tasks.h"
#include "dbc_events.h"

static const char *TAG = "MAIN";

// Event handler for DBC extracted values
static void dbc_event_handler(void* handler_args, esp_event_base_t base, int32_t id, void* event_data) {
    if (base != DBC_EVENT_BASE) return;
    
    if (id == DBC_EVENT_ENGINE_DATA_RX) {
        dbc_engine_data_event_t *data = (dbc_engine_data_event_t *)event_data;
        ESP_LOGI(TAG, "[PubSub] Received EngineData: RPM=%.2f, Temp=%.2f", data->rpm, data->temperature);
    } 
    else if (id == DBC_EVENT_STATUS_INFO_RX) {
        dbc_status_info_event_t *data = (dbc_status_info_event_t *)event_data;
        ESP_LOGI(TAG, "[PubSub] Received StatusInfo: ErrorCode=%.0f", data->error_status);
    }
}

void app_main(void)
{
    ESP_LOGI(TAG, "System booting, initializing components.");
    
    // 0. Initialize the default event loop for Publish/Subscribe
    esp_event_loop_create_default();
    
    // Subscribe to DBC generic events
    esp_event_handler_register(DBC_EVENT_BASE, ESP_EVENT_ANY_ID, dbc_event_handler, NULL);
    
    // 1. Initialize strictly hardware
    if (twai_app_init() != ESP_OK) {
        ESP_LOGE(TAG, "TWAI initialization failed. Halting.");
        return;
    }
    
    // 2. Start the logic/processing tasks connected to the DBC layer
    dbc_tasks_init();
    
    ESP_LOGI(TAG, "System active.");
}
