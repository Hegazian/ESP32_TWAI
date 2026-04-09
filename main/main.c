#include "esp_log.h"
#include "twai_driver.h"
#include "dbc_tasks.h"

static const char *TAG = "MAIN";

void app_main(void)
{
    ESP_LOGI(TAG, "System booting, initializing components.");
    
    // 1. Initialize strictly hardware
    if (twai_app_init() != ESP_OK) {
        ESP_LOGE(TAG, "TWAI initialization failed. Halting.");
        return;
    }
    
    // 2. Start the logic/processing tasks connected to the DBC layer
    dbc_tasks_init();
    
    ESP_LOGI(TAG, "System active.");
}
