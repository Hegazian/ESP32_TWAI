# ESP32-S3 TWAI/CAN with DBC Parsing 🚗

A professional-grade ESP-IDF project implementing a Two-Wire Automotive Interface (TWAI) on the ESP32-S3 N16R8. 
This project integrates CAN bus initialization with an automated build-time DBC parsing engine.

## 🏗️ Architecture Stack
We've decoupled the system into two robust micro-components to ensure maximum flexibility and safety:

- **`twai_driver`**: Encapsulates all raw ESP32-S3 hardware configurations and handles the underlying lifecycle of the CAN tranceiver via FreeRTOS.
- **`dbc_engine`**: An upper-level logical abstraction block. At compile-time, it digests the `demo.dbc` layout, generates highly efficient C structs and packing wrappers (via `cantools`), and spawns dedicated FreeRTOS threads (`Rx_Task` and `Tx_Task`) to pipe binary messages into physical signal values!

## 🔌 Hardware Configuration
By default, the controller is tied to the following pins on your ESP32-S3. Modify them within `components/twai_driver/include/twai_config.h` if your routing differs.

- **MCU**: ESP32-S3 N16R8
- **TX PIN**: `GPIO 5`
- **RX PIN**: `GPIO 6`
- **Baud Rate**: `500 kbps`

## 🛠️ Getting Started

### 1. Prerequisites
Since this project uses build-time DBC parsing (to completely avoid runtime memory and parsing delays), you must ensure your ESP-IDF Python environment has the `cantools` pack installed:
```bash
# Navigate to your ESP-IDF directory and activate the environment
. export.bat   # or export.sh on Linux
pip install cantools
```

### 2. Modifying the Matrix
You can customize the CAN frame layouts out of the box by dragging any standard `.dbc` file into `components/dbc_engine/` and renaming it to `demo.dbc`. Alternatively, update the hardcoded filename located in `components/dbc_engine/CMakeLists.txt`.

### 3. Build & Flash
Once configured, simply build and deploy!
```bash
idf.py build
idf.py -p COM_PORT flash monitor
```

## 📜 Behavior
When booted, the system will spool up two tasks. 
- The `Tx_Task` will spoof CAN frames acting like an engine status block on the 500k baud network.
- The `Rx_Task` will continuously trap any matching packets off the bus inline, using the generated DBC struct APIs to decode the data signals physically and streaming them to the serial monitor.
