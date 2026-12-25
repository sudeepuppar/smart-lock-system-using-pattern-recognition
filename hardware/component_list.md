# Hardware Components List

This document provides the list of hardware components used in the development of the Smart Lock System based on Magnetic Pattern Recognition.

## 1. Hardware Components

| Sl. No. | Component | Description | Purpose |
|---|---|---|---|
| 1 | Infineon MS2GO Development Kit | XMC1100-based development platform | Main controller for sensor interfacing and pattern recognition |
| 2 | TLE493D-P3B6 3D Magnetic Sensor | 3-axis magnetic field sensor | Measures magnetic field along X, Y and Z axes |
| 3 | SG90 Servo Motor | Micro servo motor | Controls the locking and unlocking mechanism |
| 4 | Permanent Magnet | Magnetic input device | Used to enter the unlocking pattern |
| 5 | Green LED | Visual indicator | Indicates successful authentication |
| 6 | Red LED | Visual indicator | Indicates incorrect pattern or access denial |

## 2. Main Controller

**Infineon MS2GO Development Kit (XMC1100)**

The MS2GO development kit is used as the main hardware platform for the project.

Responsibilities:
- Communicates with the magnetic sensor.
- Reads and processes sensor measurements.
- Executes the pattern recognition algorithm.
- Validates the entered pattern.
- Controls the servo motor and LED indicators.

## 3. Magnetic Sensor

**TLE493D-P3B6 3D Magnetic Sensor**

The sensor detects magnetic field variations in three dimensions.

Measured parameters:
- X-axis magnetic field
- Y-axis magnetic field
- Z-axis magnetic field

The sensor measurements are used to identify the position of the magnet over the 3×3 grid.

## 4. Actuator

**SG90 Servo Motor**

The servo motor is used to operate the locking mechanism.

- Correct pattern: Servo rotates to the configured unlocking position.
- Incorrect pattern: Lock remains secured.

## 5. Input Device

**Permanent Magnet**

A permanent magnet acts as the user input device. By moving the magnet over the 3×3 grid, the user enters a predefined unlocking pattern.

The magnetic sensor captures the corresponding magnetic field measurements.

## 6. Output Indicators

**Green LED**
- Turns ON when the entered pattern matches the stored pattern.

**Red LED**
- Turns ON when the entered pattern is incorrect.

## 7. Communication and Programming

| Parameter | Technology |
|---|---|
| Development Platform | Infineon MS2GO Kit |
| Microcontroller | XMC1100 |
| Programming Language | Embedded C |
| Sensor Communication | I2C |
| Sensor Measurement | 3D Magnetic Field (X, Y, Z) |
| Motor Control | PWM |
| Position Recognition | Reference-based distance calculation |

## 8. Hardware Integration

All the hardware components are integrated with the XMC1100 development platform.

The magnetic sensor provides real-time magnetic field measurements, which are processed by the microcontroller. Based on the pattern validation result, the controller operates the servo motor and LED indicators to provide access control.

---

**Project:** Smart Lock System Using Magnetic Pattern Recognition

**Platform:** Infineon MS2GO Development Kit (XMC1100)

**Domain:** Embedded Systems and Sensor Interfacing
