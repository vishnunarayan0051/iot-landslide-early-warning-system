# IoT-Based Landslide Early Warning and Alerting System

## Project Overview

This project is an IoT-based prototype designed to monitor environmental and ground-related conditions using an ESP8266 NodeMCU and multiple sensors.

The system collects sensor readings, communicates data through Wi-Fi and displays monitoring information using the Blynk IoT platform.

The project explores how IoT technology can support the monitoring of conditions associated with slope instability.

## System Architecture

![System Architecture](Images/IoT%20Landslide%20Warning%20System%20Architecture.png)

## Objectives

- Monitor soil moisture conditions.
- Detect rainfall using a rain sensor.
- Monitor changes in slope inclination using a tilt sensor.
- Detect vibrations using a vibration sensor.
- Display sensor readings through the Blynk IoT platform.
- Generate a warning based on configured sensor conditions.

## Hardware Components

- ESP8266 NodeMCU
- Soil moisture sensor
- Rain detection sensor
- Tilt sensor
- Vibration sensor
- Weight/load sensor (part of the original prototype)
- HX711 load-cell amplifier
- LEDs associated with the load-sensor setup
- Breadboard and jumper wires
- Power supply

## Technologies Used

- Arduino IDE
- Embedded C/C++
- ESP8266 Wi-Fi
- Blynk IoT Platform

## Working Principle

The NodeMCU reads data from connected sensors and sends monitoring information to the Blynk platform through Wi-Fi.

The reconstructed monitoring code checks the digital outputs of the soil moisture, rain, tilt and vibration sensors. It also reads the analog soil moisture value.

The improved implementation counts the number of sensors indicating danger. When at least two digital sensor danger conditions are detected, the system generates a warning status and sends the information to Blynk.

## Source Code

This repository contains two software versions:

- **Reconstructed Version:** Recreated based on the available project information because the original source code was unavailable.
- **Improved Version:** Includes configurable warning logic, periodic sensor monitoring and Wi-Fi/Blynk reconnection handling.

The improved code has successfully compiled in Arduino IDE but has not been tested on the original physical hardware.

## Project Photographs

Original photographs of the physical prototype are available in the [`Images`](Images/) folder.

## Limitations

- The reconstructed source code has not been tested on the original hardware.
- Sensor polarity and calibration require verification.
- The warning logic requires practical validation.
- The current warning threshold is a demonstration rule, not a scientifically validated landslide prediction method.
- This prototype is not a certified landslide prediction or public safety warning system.

## Future Improvements

- Improve sensor calibration and warning logic.
- Add reliable connection monitoring.
- Improve device security and communication.
- Implement data logging and historical analysis.
- Perform field testing and evaluate warning reliability.

## Project Status

Original physical prototype photographs are available. The software is reconstructed and improved based on the project's architecture. Compilation has been completed, but physical hardware testing remains pending.

## Repository Structure

```text
iot-landslide-early-warning-system/
├── Images/
├── Source-code/
│   ├── Reconstructed-version/
│   └── Improved-version/
├── Documentation/
│   └── Project-Report.md
└── README.md
```
