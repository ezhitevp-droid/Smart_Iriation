# 🌱 Smart Irrigation System Using ESP32 and IoT

## 📌 Project Overview

The Smart Irrigation System is an IoT-based agricultural automation project designed to optimize water usage by automatically controlling a water pump based on soil moisture levels and weather forecasts.

The system uses an ESP32 microcontroller, soil moisture sensor, relay module, and Blynk IoT dashboard. It also integrates OpenWeatherMap API to retrieve weather forecast information and prevent unnecessary irrigation when rain is expected.

Users can monitor soil conditions and control the water pump remotely through a mobile dashboard with both automatic and manual operating modes.

## 🎯 Objectives

- Automate agricultural irrigation.
- Monitor soil moisture in real time.
- Retrieve weather forecast information.
- Reduce unnecessary water consumption.
- Provide remote pump control through an IoT dashboard.
- Support automatic and manual operating modes.

## 🛠️ Components Required

| Component | Quantity |
|---|---:|
| ESP32 Development Board | 1 |
| Soil Moisture Sensor | 1 |
| Relay Module | 1 |
| DC Water Pump | 1 |
| External Power Supply | 1 |
| Jumper Wires | As required |

## 💻 Technologies Used

- Embedded C/C++
- ESP32
- Arduino IDE
- Blynk IoT Platform
- OpenWeatherMap API
- Wi-Fi Communication
- ArduinoJson Library

## ⚙️ Working Principle

1. The soil moisture sensor continuously measures the moisture level in the soil.
2. ESP32 processes the sensor readings.
3. Weather information is retrieved from OpenWeatherMap through Wi-Fi.
4. The controller checks soil moisture and expected rainfall.
5. If the soil is dry and rain is not expected, the water pump automatically turns ON.
6. When the soil reaches the required moisture level, the pump turns OFF.
7. Users can manually control the pump through the Blynk dashboard.
8. Real-time sensor readings and pump status are displayed on the dashboard.

## 🔌 Pin Configuration

| Component | ESP32 GPIO |
|---|---|
| Soil Moisture Sensor | GPIO 34 |
| Relay Module | GPIO 26 |

## 📱 Dashboard Features

- Automatic irrigation control
- Manual pump ON/OFF control
- Live soil moisture monitoring
- Pump status indication
- Weather forecast monitoring
- Remote operation through Blynk

## 🚀 Installation and Setup

1. Install Arduino IDE.
2. Install the ESP32 board package.
3. Install Blynk and ArduinoJson version 7 libraries.
4. Create a Blynk IoT account and configure the dashboard.
5. Obtain an OpenWeatherMap API key.
6. Add your Wi-Fi credentials, Blynk credentials, and API key to the Arduino code.
7. Connect the components according to the pin configuration.
8. Upload the program to ESP32.
9. Open the Blynk dashboard and test automatic and manual operation.

## 🌍 Applications

- Smart agriculture
- Home gardening
- Greenhouse irrigation
- Automated farming
- Water conservation systems
- IoT-based agricultural monitoring

## 🌟 Advantages

- Reduces unnecessary water usage.
- Minimizes manual irrigation work.
- Provides remote monitoring and control.
- Considers weather conditions before irrigation.
- Supports efficient agricultural water management.

## 🔮 Future Enhancements

- Integration with multiple soil moisture sensors.
- Rain sensor integration.
- AI-based irrigation scheduling.
- Water level monitoring.
- Solar-powered irrigation system.
- Historical data analysis and cloud storage.

## 👨‍💻 Project Category

Embedded Systems | Internet of Things (IoT) | Smart Agriculture | Automation

## 📌 Conclusion

The Smart Irrigation System demonstrates how embedded systems and IoT technologies can improve agricultural efficiency through intelligent water management. By combining soil moisture monitoring, weather information, and remote pump control, this project provides a practical approach to sustainable irrigation.
