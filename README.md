# Neo Motion Belt

**Neo Motion** is an advanced, multi-sensor wearable prototype built on the ESP32 platform. Designed for comprehensive maternal and fetal monitoring, it seamlessly integrates high-speed biometric data acquisition with real-time wireless telemetry.

The system utilizes an RTOS (Real-Time Operating System) architecture to simultaneously process high-frequency analog signals (ECG) and slower digital I2C sensors (IMU, SpO₂) without bottlenecks, streaming the unified data over Bluetooth Low Energy (BLE).

## Key Features
*   **Maternal ECG Tracking:** Utilizes the AD8232 sensor for high-resolution (100 Hz) electrocardiogram waveform capture, complete with hardware leads-off detection.
*   **Fetal Movement (IMU):** Employs an MPU6050 6-axis accelerometer and gyroscope to track micro-movements at 50 Hz.
*   **Pulse Oximetry & HR:** Uses the MAX30102 sensor for continuous IR and Red LED photoplethysmography (PPG).
*   **FreeRTOS Concurrency:** Implements a multi-core, queue-based architecture to decouple high-speed analog sampling from blocking I2C reads and BLE transmissions.
*   **BLE Telemetry:** Acts as a BLE Server (`NeoMotion_Belt`), broadcasting sensor data in real-time to connected client applications via dedicated characteristics.

## Hardware Requirements
* ESP32 Development Board
* MPU6050 Sensor Module
* MAX30102 Pulse Oximeter Module
* AD8232 ECG Sensor Module
* Jumper wires

## Wiring & Pinout
**CRITICAL WARNING:** Do not connect any sensors or wires to `GPIO 0`, `GPIO 2`, `GPIO 5`, `GPIO 12`, or `GPIO 15` during startup. These are strapping pins, and pulling them high/low can cause fatal flash memory errors (`Failed to communicate with the flash chip` / `Error 0105`).

### MPU6050 Wiring (I2C Bus 0)
| MPU6050 Pin | ESP32 Pin | Notes |
| :--- | :--- | :--- |
| **VCC** | **3V3** | Use 5V/VIN only if your MPU6050 has an onboard voltage regulator. |
| **GND** | **GND** | Common ground. |
| **SCL** | **GPIO 22** | Default I2C0 Clock. |
| **SDA** | **GPIO 21** | Default I2C0 Data. |

*(Note: Leave INT, AD0, XDA, and XCL disconnected unless specifically needed. AD0 pulled HIGH changes the I2C address to 0x69 instead of 0x68).*

### MAX30102 Wiring (I2C Bus 1)
| MAX30102 Pin | ESP32 Pin | Notes |
| :--- | :--- | :--- |
| **VIN/VCC** | **3V3** | Typically requires 3.3V power. |
| **GND** | **GND** | Common ground. |
| **SCL** | **GPIO 17** | Secondary I2C Clock (TX2). |
| **SDA** | **GPIO 16** | Secondary I2C Data (RX2). |

### AD8232 ECG Wiring
| AD8232 Pin | ESP32 Pin | Notes |
| :--- | :--- | :--- |
| **3.3V** | **3V3** | Power supply. |
| **GND** | **GND** | Common ground. |
| **OUTPUT** | **GPIO 34** | Analog output signal (reads the ECG). |
| **LO+** | **GPIO 25** | Leads-Off Positive (digital high if disconnected). |
| **LO-** | **GPIO 26** | Leads-Off Negative (digital high if disconnected). |
| **SDN** | **GPIO 27** | Shutdown pin (pulled high in code to enable sensor). |

## Software Architecture
The firmware is built using PlatformIO and the Arduino framework. It leverages **FreeRTOS** to ensure flawlessly timed data streams:
*   **Core 1 (TaskECG):** Samples the AD8232 at a strict 100 Hz interval and pushes to a queue.
*   **Core 0 (TaskI2C):** Manages the dual I2C buses, utilizing non-blocking FIFO reads to acquire MPU6050 and MAX30102 data accurately.
*   **Core 1 (TaskBLE):** Drains the data queues continuously and pushes the latest readings via BLE Notifications to the client app.

## Troubleshooting Common Issues

### 1. I2C Errors (`Error 263` or `Error -1` in Serial Monitor)
If you see intermittent error messages from `Wire.cpp` and distorted readings, your I2C connection is dropping packets. 
* Check for loose jumper wires on your breadboard.
* Ensure you have solid connections on SDA and SCL.
* Keep I2C wires as short as possible to avoid electrical noise.

### 2. Flash / Upload Errors (`MD5 of file does not match` or `No serial data received`)
This project's `platformio.ini` is specifically configured to bypass the `esptool.py` stub (`upload_flags = --no-stub`) and uploads at `115200` baud. This resolves widespread bugs where the ESP32 auto-reset circuit fails to enter bootloader mode properly. If you still encounter issues uploading:
* Press and hold the `BOOT` button on the ESP32 the moment the terminal says `Connecting...`.

## How to Run & Test
1. Open this folder in VSCode with the PlatformIO extension installed.
2. Build and upload to your board using the checkmark and arrow icons at the bottom of VSCode, or run:
   ```bash
   pio run -t upload
   ```
3. To view raw fallback data, open the Serial Monitor at `115200` baud:
   ```bash
   pio device monitor
   ```
4. **To Test BLE Streaming:** 
   * Run the included `test_ble.py` script on your machine to connect to the belt and verify the exact transmission frequencies (Hz).
   * Alternatively, use a smartphone app like **nRF Connect** or **LightBlue**, connect to the `NeoMotion_Belt` device, and subscribe to the characteristics under the `4fafc201...` Service UUID.
