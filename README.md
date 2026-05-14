# Air-Quality-Sensor

## Introduction

An advanced IoT air quality monitoring system built with ESP32 microcontroller that provides real-time measurements of environmental parameters. This project integrates multiple high-precision sensors to track air quality metrics, temperature, humidity, and atmospheric pressure, while offering flexible data storage options for cloud-based analytics and long-term monitoring.

### Key Features

- **Real-Time Monitoring**: Continuous measurement of air quality, temperature, humidity, and barometric pressure
- **Multi-Sensor Integration**:
  - **PMS5003**: Particulate Matter (PM2.5, PM10) sensor for air quality assessment
  - **BME680**: Environmental sensor for temperature, humidity, pressure, and gas resistance
  - **DS3231**: Highly accurate real-time clock for timestamped data logging
- **Flexible Data Storage**: 
  - Local storage via SD Card for offline data logging
  - Cloud connectivity through MQTT for remote monitoring and data transmission
- **IoT Enabled**: Seamless integration with cloud platforms via MQTT protocol for real-time data visualization and analysis