**IoT-Based Landslide Early Warning and Alerting System**



**Project Overview**



This project is an IoT-based prototype designed to monitor environmental and ground-related conditions using an ESP8266 NodeMCU and multiple sensors.



The system collects sensor readings, communicates data through Wi-Fi and displays monitoring information using the Blynk IoT platform. A buzzer provides a local alert when the configured warning condition is detected.



**Objectives**



\- Monitor soil moisture conditions.

\- Detect rainfall using a rain sensor.

\- Monitor tilt and vibration.

\- Display sensor readings through Blynk.

\- Provide a local buzzer alert.



**Hardware Components**



\- ESP8266 NodeMCU

\- Soil moisture sensor

\- Rain detection sensor

\- Tilt sensor

\- Vibration sensor

\- Weight/load sensor (part of the original prototype)

\- Buzzer

\- LEDs

\- Breadboard and jumper wires



**Technologies Used**



\- Arduino IDE

\- Embedded C/C++

\- ESP8266 Wi-Fi

\- Blynk IoT Platform



# Working Principle



The NodeMCU reads data from connected sensors and sends the readings to the Blynk platform through Wi-Fi.



The reconstructed monitoring code checks the digital outputs of the soil moisture, rain, tilt and vibration sensors. When the configured warning condition is satisfied, the buzzer is activated and the warning status is sent to Blynk.



**Source Code**



The repository contains a reconstructed and improved ESP8266 monitoring program.



The code has not been verified on the original physical hardware.



**Project Photographs**



Original photographs of the physical prototype are available in the `Images` folder.



**Limitations**



\- The reconstructed source code has not been tested on the original hardware.

\- Sensor polarity and calibration require verification.

\- The warning logic requires practical validation.

\- This prototype is not a certified landslide prediction or public safety warning system.



**Future Improvements**



\- Improve sensor calibration and warning logic.

\- Add reliable connection monitoring.

\- Improve device security and communication.

\- Perform field testing and evaluate warning reliability.



**Project Status**



Physical prototype photographs are available. The current software is a reconstructed version based on the project's architecture.



