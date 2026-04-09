#ifndef TWAI_CONFIG_H
#define TWAI_CONFIG_H

#include "driver/twai.h"

// Hardware Configuration
#define TWAI_TX_PIN 5
#define TWAI_RX_PIN 6

// Timing Configuration (500 kbps)
#define TWAI_TIMING_CONFIG TWAI_TIMING_CONFIG_500KBITS()

// Filter Configuration (Accept all packets)
#define TWAI_FILTER_CONFIG TWAI_FILTER_CONFIG_ACCEPT_ALL()

// General Configuration
#define TWAI_GENERAL_CONFIG                                                    \
  {.mode = TWAI_MODE_NORMAL,                                                   \
   .tx_io = TWAI_TX_PIN,                                                       \
   .rx_io = TWAI_RX_PIN,                                                       \
   .clkout_io = TWAI_IO_UNUSED,                                                \
   .bus_off_io = TWAI_IO_UNUSED,                                               \
   .tx_queue_len = 10,                                                         \
   .rx_queue_len = 10,                                                         \
   .alerts_enabled = TWAI_ALERT_NONE,                                          \
   .clkout_divider = 0,                                                        \
   .intr_flags = ESP_INTR_FLAG_LEVEL1}

#endif // TWAI_CONFIG_H
