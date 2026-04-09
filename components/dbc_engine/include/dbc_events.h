#ifndef DBC_EVENTS_H
#define DBC_EVENTS_H

#include "esp_event.h"

// Declare the Custom Event Base
ESP_EVENT_DECLARE_BASE(DBC_EVENT_BASE);

// Enumerate the custom event IDs
typedef enum {
    DBC_EVENT_ENGINE_DATA_RX,
    DBC_EVENT_STATUS_INFO_RX
} dbc_event_id_t;

// Define payload structures containing the fully physically decoded types
typedef struct {
    float rpm;
    float temperature;
} dbc_engine_data_event_t;

typedef struct {
    float error_status;
} dbc_status_info_event_t;

#endif // DBC_EVENTS_H
