# Hydroponics Container Farming System Using ESP32

## Diploma Final Year Project – Electronics Engineering

## 📌 Project Overview

The **Hydroponics Container Farming System** is an electronics and IoT-based project developed as part of my Diploma Final Year Project in Electronics Engineering. The system is designed to monitor and control important environmental parameters in a container-based hydroponic farming setup using an ESP32 microcontroller.

It integrates sensors, actuators, temperature management, grow lighting, water circulation, and remote monitoring concepts to support a controlled environment for hydroponic plant cultivation.

## 🎯 Project Objectives

- Monitor water temperature, air temperature, humidity, and pH levels.
- Control RGB grow lights for plant illumination.
- Manage water circulation using a pump.
- Control a Peltier-based heating and cooling system.
- Operate circulation and exhaust fans.
- Support local monitoring through a TFT display.
- Provide remote monitoring and control through a web interface and the Blynk IoT platform.
- Provide manual switches for controlling selected functions.

## ⚙️ Hardware Components

- ESP32 development board
- DS18B20 waterproof temperature sensor
- DHT11 temperature and humidity sensor
- Analog pH sensor module
- ILI9341 TFT display
- RGB LED grow light
- Peltier thermoelectric module and controller
- Water circulation pump
- Internal circulation fan
- Peltier heatsink cooling fan
- Exhaust fans
- Relay modules or suitable switching drivers
- Power supply and connecting wires
- Manual control switches

## 💻 Software and Technologies

- Arduino IDE
- Embedded C/C++ programming
- ESP32 Wi-Fi connectivity
- Blynk IoT platform
- WebServer library for the web interface
- TFT_eSPI library for the TFT display
- OneWire and DallasTemperature libraries
- DHT sensor library
- Preferences library for saving settings

## 🔍 Main Features

### 1. Sensor Monitoring
The system reads water temperature using the DS18B20 sensor, air temperature and humidity using the DHT11, and pH through an analog pH sensor module.

### 2. Temperature Management
A Peltier module with a suitable controller is intended to regulate water temperature by supporting heating and cooling modes.

### 3. Automated Grow Lighting
An RGB LED grow light provides adjustable colour output and brightness. Configurable lighting hours are included in the control design.

### 4. Water Circulation
A water pump circulates water through the hydroponic setup. Configurable pump operating and resting intervals are included in the system settings.

### 5. Cooling and Ventilation
Internal circulation, Peltier heatsink cooling, and exhaust fans support airflow and heat management.

### 6. Local and Remote Control
The project design supports a TFT display, a Wi-Fi-based web interface, the Blynk IoT platform, and manual switches for selected operations.

### 7. Configurable Parameters
The firmware structure includes adjustable water-temperature targets, pH limits, LED settings, and operating schedules. Settings are designed to be saved in ESP32 flash memory.

## 🔌 ESP32 Pin Configuration

| Component | ESP32 GPIO |
|---|---:|
| DS18B20 temperature sensor | GPIO 4 |
| DHT11 sensor | GPIO 15 |
| Analog pH sensor output | GPIO 34 |
| RGB LED – Red | GPIO 25 |
| RGB LED – Green | GPIO 26 |
| RGB LED – Blue | GPIO 27 |
| Peltier enable | GPIO 32 |
| Peltier mode control | GPIO 33 |
| Water pump | GPIO 13 |
| Internal circulation fan | GPIO 14 |
| Peltier cooling fan | GPIO 16 |
| Exhaust fan 1 | GPIO 17 |
| Exhaust fan 2 | GPIO 5 |
| Manual pump switch | GPIO 12 |
| Manual lighting switch | GPIO 19 |
| Manual Peltier switch | GPIO 21 |
| Manual fan switch | GPIO 22 |

**Note:** TFT display pins are configured separately in the `TFT_eSPI` library. Verify the final wiring before using these pin assignments, especially where GPIO pins may conflict.

## 📚 Required Arduino Libraries

Install the following libraries through the Arduino IDE Library Manager:

- OneWire
- DallasTemperature
- DHT sensor library by Adafruit
- Adafruit Unified Sensor
- TFT_eSPI
- Blynk

The `WiFi`, `WebServer`, and `Preferences` libraries are provided by the ESP32 Arduino core.

## 🚀 Setup and Installation

1. Install the Arduino IDE and configure ESP32 board support.
2. Install the required libraries.
3. Connect the sensors, display, actuators, and switching circuits according to the final circuit diagram.
4. Configure the TFT display pins in the `TFT_eSPI` library.
5. Enter the Wi-Fi credentials and Blynk template details and authentication token in the firmware.
6. Calibrate the pH sensor using appropriate calibration solutions.
7. Select the correct ESP32 board and COM port in Arduino IDE.
8. Compile and upload the firmware.
9. Test each sensor and actuator individually before running the complete system.

## ⚠️ Safety and Calibration

- Use suitable driver circuits for the pump, fans, RGB lighting, and Peltier module.
- Do not power high-current loads directly from ESP32 GPIO pins.
- Provide an appropriately rated power supply for the Peltier module and other loads.
- Check relay logic and electrical connections before powering the system.
- Calibrate the pH sensor before relying on its readings.
- Verify temperature control and operating limits before connecting plants to the system.

## 🎓 Learning Outcomes

This project provided practical experience in:

- ESP32-based embedded system development
- Sensor interfacing and analog signal measurement
- Actuator and relay control
- Wi-Fi and IoT integration
- Arduino IDE programming
- Hardware integration and troubleshooting
- Environmental monitoring and control system design

## 📌 Project Status

Developed as a **Diploma Final Year Project in Electronics Engineering**. The supplied firmware document contains the initial code structure for sensor readings, settings, and actuator functions. Complete operation of the TFT display, web interface, Blynk integration, and automatic control depends on the corresponding implementation and hardware testing.

## 📄 License

This project is shared for educational and learning purposes. Add a specific open-source license if you intend to permit reuse or redistribution under defined terms.
