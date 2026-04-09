#ifndef TWAI_DRIVER_H
#define TWAI_DRIVER_H

#include "esp_err.h"

/**
 * @brief Initialize the TWAI driver with the configuration from twai_config.h
 * @return ESP_OK on success, otherwise error code
 */
esp_err_t twai_app_init(void);

#endif // TWAI_DRIVER_H
