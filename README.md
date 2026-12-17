# School Zone Speed Detection System

A team project completed as part of the **Microcontrollers course** in Semester 5 of B.Tech Computer Science and Engineering.

## About the Project

This project is a working prototype of a school zone vehicle speed detection system using the STM32F401CCU6 microcontroller.

It measures the speed of a passing vehicle using three IR sensors and identifies whether the vehicle exceeds the specified speed limit.

## Features
- Detects vehicles using three IR sensors.
- Calculates vehicle speed using the time difference between sensor detections.
- Displays the measured speed on an LCD.
- Detects overspeeding based on a 20 km/h speed limit.
- Activates a buzzer and red LED when overspeeding is detected.

## Hardware Components
- STM32F401CCU6 microcontroller
- Three IR sensors
- 20×4 I2C LCD
- Buzzer
- Red LED

## Software and Tools
- Arduino IDE
- C++ (Arduino framework)

## Working Principle

The first two IR sensors are used to calculate vehicle speed based on the known distance between them and the time taken by the vehicle to travel that distance.

The third IR sensor triggers the speed status check. If the calculated speed exceeds 20 km/h, the buzzer and red LED are activated.

## Project Details
- **Course:** Microcontrollers
- **Semester:** 5
- **Project Type:** Team Project
- **Controller:** STM32F401CCU6
