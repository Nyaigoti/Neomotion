# Neo Motion

A motion and vitals tracking project utilizing the ESP32 microcontroller, the MPU6050 6-axis accelerometer/gyroscope, and the MAX30102 Pulse Oximeter and Heart-Rate sensor.

## Hardware Requirements
* ESP32 Development Board
* MPU6050 Sensor Module
* MAX30102 Pulse Oximeter Module
* AD8232 ECG Sensor Module
* Jumper wires

## Wiring & Pinout
**CRITICAL WARNING:** Do not connect any sensors or wires to `GPIO 0`, `GPIO 2`, `GPIO 5`, `GPIO 12`, or `GPIO 15` during startup. These are strapping pins, and pulling them high/low can cause fatal flash memory errors (`Failed to communicate with the flash chip` / `Error 0105`).

### MPU6050 Wiring
Connect the MPU6050 to the ESP32 as follows:

| MPU6050 Pin | ESP32 Pin | Notes |
| :--- | :--- | :--- |
| **VCC** | **3V3** | Use 5V/VIN only if your MPU6050 has an onboard voltage regulator. |
| **GND** | **GND** | Common ground. |
| **SCL** | **GPIO 22** | Default I2C0 Clock. |
| **SDA** | **GPIO 21** | Default I2C0 Data. |

*(Note: Leave INT, AD0, XDA, and XCL disconnected unless specifically needed. AD0 pulled HIGH changes the I2C address to 0x69 instead of 0x68).*

### MAX30102 Wiring
Connect the MAX30102 to the ESP32 using the second I2C bus:

| MAX30102 Pin | ESP32 Pin | Notes |
| :--- | :--- | :--- |
| **VIN/VCC** | **3V3** | Typically requires 3.3V power. |
| **GND** | **GND** | Common ground. |
| **SCL** | **GPIO 17** | Secondary I2C Clock (TX2). |
| **SDA** | **GPIO 16** | Secondary I2C Data (RX2). |

### AD8232 ECG Wiring
Connect the AD8232 analog pins and control lines:

| AD8232 Pin | ESP32 Pin | Notes |
| :--- | :--- | :--- |
| **3.3V** | **3V3** | Power supply. |
| **GND** | **GND** | Common ground. |
| **OUTPUT** | **GPIO 34** | Analog output signal (reads the ECG). |
| **LO+** | **GPIO 25** | Leads-Off Positive (digital high if disconnected). |
| **LO-** | **GPIO 26** | Leads-Off Negative (digital high if disconnected). |
| **SDN** | **GPIO 27** | Shutdown pin (pulled high in code to enable sensor). |

## Troubleshooting Common Issues

### 1. I2C Errors (`Error 263` or `Error -1` in Serial Monitor)
If you see intermittent error messages from `Wire.cpp` and distorted readings, your I2C connection is dropping packets. 
* Check for loose jumper wires on your breadboard.
* Ensure you have solid connections on SDA and SCL.
* Keep I2C wires as short as possible to avoid electrical noise.

### 2. Flash / Upload Errors (`MD5 of file does not match` or `No serial data received`)
This project's `platformio.ini` is specifically configured to bypass the `esptool.py` stub (`upload_flags = --no-stub`) and uploads at `115200` baud. This resolves widespread bugs where the ESP32 auto-reset circuit fails to enter bootloader mode properly. If you still encounter issues uploading:
* Press and hold the `BOOT` button on the ESP32 the moment the terminal says `Connecting...`.

## How to Run
1. Open this folder in VSCode with the PlatformIO extension installed.
2. Build and upload to your board using the checkmark and arrow icons at the bottom of VSCode, or run:
   ```bash
   pio run -t upload
   ```
3. Open the Serial Monitor at `115200` baud to view the live X/Y/Z tracking data!
   ```bash
   pio device monitor
   ```
