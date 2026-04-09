#include "dbc_tasks.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/twai.h"
#include "esp_log.h"

// Generated DBC
#include "demo.h"

#include "esp_event.h"
#include "dbc_events.h"

static const char *TAG = "DBC_TASKS";

// Define the event base strictly here
ESP_EVENT_DEFINE_BASE(DBC_EVENT_BASE);

static void Rx_Task(void *arg)
{
    ESP_LOGI(TAG, "Rx_Task started");
    twai_message_t message;
    
    while (1) {
        if (twai_receive(&message, portMAX_DELAY) == ESP_OK) {
            ESP_LOGI(TAG, "rx msg, id: 0x%lx, dlc: %d", message.identifier, message.data_length_code);
            
            if (message.identifier == DEMO_ENGINE_DATA_FRAME_ID) {
                struct demo_engine_data_t engine_data;
                int res = demo_engine_data_unpack(&engine_data, message.data, message.data_length_code);
                if (res == 0) {
                    dbc_engine_data_event_t evt_payload = {
                        .rpm = demo_engine_data_rpm_decode(engine_data.rpm),
                        .temperature = demo_engine_data_temperature_decode(engine_data.temperature)
                    };
                    esp_event_post(DBC_EVENT_BASE, DBC_EVENT_ENGINE_DATA_RX, &evt_payload, sizeof(evt_payload), portMAX_DELAY);
                }
            } else if (message.identifier == DEMO_STATUS_INFO_FRAME_ID) {
                struct demo_status_info_t status_info;
                if (demo_status_info_unpack(&status_info, message.data, message.data_length_code) == 0) {
                    dbc_status_info_event_t evt_payload = {
                        .error_status = demo_status_info_error_status_decode(status_info.error_status)
                    };
                    esp_event_post(DBC_EVENT_BASE, DBC_EVENT_STATUS_INFO_RX, &evt_payload, sizeof(evt_payload), portMAX_DELAY);
                }
            }
        }
    }
}

static void Tx_Task(void *arg)
{
    ESP_LOGI(TAG, "Tx_Task started");
    
    while (1) {
        struct demo_status_info_t status_info;
        status_info.error_status = demo_status_info_error_status_encode(12);
        
        twai_message_t tx_msg;
        tx_msg.identifier = DEMO_STATUS_INFO_FRAME_ID;
        tx_msg.extd = 0;
        tx_msg.rtr = 0;
        tx_msg.data_length_code = DEMO_STATUS_INFO_LENGTH;
        
        demo_status_info_pack(tx_msg.data, &status_info, tx_msg.data_length_code);
        
        if (twai_transmit(&tx_msg, pdMS_TO_TICKS(1000)) == ESP_OK) {
            ESP_LOGI(TAG, "Successfully sent StatusInfo msg");
        } else {
            ESP_LOGE(TAG, "Failed to queue StatusInfo msg for transmission");
        }
        
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void dbc_tasks_init(void)
{
    xTaskCreatePinnedToCore(Rx_Task, "TWAI_RX_TASK", 4096, NULL, 5, NULL, tskNO_AFFINITY);
    xTaskCreatePinnedToCore(Tx_Task, "TWAI_TX_TASK", 4096, NULL, 5, NULL, tskNO_AFFINITY);
}
