## Overview

This workspace contains various Arduino/ESP32 example projects for sensors, displays, SD cards, MQTT, and I2C. Each folder contains a single `.ino` file. Below is a summary of each project and how to use it.

---

### 1. test_blink
- **Purpose:** Basic LED blink example.
- **How to use:** Upload to your board. The onboard LED (GPIO 2) will blink every second.

### 2. test_sdcard
- **Purpose:** Test SD card initialization and display card info.
- **How to use:** Connect SD card to CS pin 5. Open Serial Monitor at 115200 baud to see results.

### 3. SdInfo
- **Purpose:** Advanced SD card info and register analysis.
- **How to use:** Upload and open Serial Monitor. Use output for online SD card register decoders.

### 4. test_pms_mqtt
- **Purpose:** Read PMS5003 sensor and send data to Adafruit IO via MQTT.
- **How to use:** Set WiFi and Adafruit IO credentials. Connect PMS5003 to UART2 (GPIO 16/17). Upload and monitor data on Adafruit IO.

### 5. test_mqtt
- **Purpose:** MQTT example with BME680 sensor and LCD.
- **How to use:** Set WiFi and MQTT broker info. Connect BME680 and LCD. Upload and monitor MQTT topic for sensor data.

### 6. test_pms5003
- **Purpose:** Read raw data from PMS5003 sensor.
- **How to use:** Connect PMS5003 to UART2 (GPIO 16/17). Open Serial Monitor to view hex output.

### 7. test_i2c
- **Purpose:** Scan and list I2C devices.
- **How to use:** Upload and open Serial Monitor. Detected I2C addresses will be printed.

### 8. test_bme_ds3231_lcd_mqtt
- **Purpose:** Read BME680 and DS3231, display on LCD, send to Adafruit IO via MQTT.
- **How to use:** Set WiFi and Adafruit IO credentials. Connect BME680, DS3231, and LCD. Upload and monitor Adafruit IO.

### 9. test_bme_serial_monitor
- **Purpose:** Read BME680 sensor and print data to Serial Monitor.
- **How to use:** Connect BME680 (I2C 0x77). Upload and open Serial Monitor for readings.

### 10. test_bme_pms_mqtt
- **Purpose:** Read BME680 and PMS5003, display on LCD, send to Adafruit IO via MQTT.
- **How to use:** Set WiFi and Adafruit IO credentials. Connect BME680, PMS5003, and LCD. Upload and monitor Adafruit IO.

### 11. test_bme_ds3231_lcd
- **Purpose:** Read BME680 and DS3231, display on LCD.
- **How to use:** Connect BME680, DS3231, and LCD. Upload and view data on LCD.

### 12. test_bme_lcd
- **Purpose:** Read BME680 and display on LCD.
- **How to use:** Connect BME680 and LCD. Upload and view data on LCD.

---

**Note:** For all projects, ensure you have the required libraries installed (Adafruit BME680, Adafruit MQTT, LiquidCrystal_I2C, RTClib, PMS, etc.) and correct wiring for your hardware.
