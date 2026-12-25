# 🔐 Smart Lock System Using Magnetic Pattern Recognition

### An Embedded Systems Project Using Infineon MS2GO Development Kit

<p align="center">
  <b>Embedded Systems | Embedded C | Sensor Interfacing | Pattern Recognition</b>
</p>

## 📌 Project Overview

This project focuses on designing and developing a smart lock system based on magnetic pattern recognition using the **Infineon MS2GO Development Kit (XMC1100)** and **TLE493D-P3B6 3D Magnetic Sensor**.

Unlike traditional password-based locking systems, this project uses a permanent magnet as an input device. The user enters a predefined pattern by moving the magnet over a 3×3 grid.

The magnetic sensor captures three-dimensional magnetic field measurements (X, Y, and Z), which are processed by the XMC1100 microcontroller to identify the corresponding grid positions.

If the entered pattern matches the stored password, the system unlocks using a servo motor. Otherwise, access is denied.

## 🎯 Project Objectives

- Develop a sensor-based smart locking mechanism.
- Implement magnetic-field-based pattern recognition.
- Interface a 3D magnetic sensor with the XMC1100 microcontroller.
- Develop embedded firmware using Embedded C.
- Implement reliable position detection and pattern validation.
- Integrate actuator control for locking and unlocking operations.

## 🛠️ Hardware Components

| Component | Purpose |
|---|---|
| Infineon MS2GO Development Kit (XMC1100) | Main microcontroller platform |
| TLE493D-P3B6 3D Magnetic Sensor | 3D magnetic field measurement |
| SG90 Servo Motor | Locking and unlocking mechanism |
| Permanent Magnet | Pattern input device |
| Green LED | Successful authentication indication |
| Red LED | Authentication failure indication |

## ⚙️ System Architecture

The system consists of four major functional blocks:

1. **Input Module:** A permanent magnet is used to enter the unlocking pattern over a 3×3 grid.
2. **Sensor Module:** The TLE493D-P3B6 captures magnetic field variations along X, Y, and Z axes.
3. **Processing Module:** The XMC1100 microcontroller processes sensor readings and identifies the magnet's position using a reference-based recognition approach.
4. **Access Control Module:** The system validates the entered pattern and controls the servo motor and LED indicators.

## 🧠 Pattern Recognition Approach

One of the major challenges in this project was accurately identifying the magnet's position over the 3×3 grid.

We developed a reference-based magnetic pattern recognition approach using calibrated magnetic field measurements.

### Key Processing Concepts

- Three-dimensional magnetic field measurement.
- Sensor calibration and reference-based classification.
- Euclidean distance-based position identification.
- Position validation and transition handling.
- Pattern sequence verification.
- Noise reduction and consecutive reading confirmation.

The system also considers intermediate magnetic positions to improve position detection and handle transitions between grid cells.

*Detailed firmware implementation, calibration data, and recognition parameters are maintained separately.*

## 🔄 System Working Flow

```text
       User Enters Pattern
               |
               v
      Permanent Magnet Input
               |
               v
       3D Magnetic Sensor
               |
               v
       X, Y, Z Measurements
               |
               v
      XMC1100 Microcontroller
               |
               v
       Position Recognition
               |
               v
       Pattern Validation
               |
          +----+----+
          |         |
       Correct   Incorrect
          |         |
          v         v
      Green LED   Red LED
          |         |
          v         v
       Unlock    Access Denied
       (Servo)   (Lock Remains)
```

## 🔓 Project Demonstration

### 1. Correct Pattern

- User enters the predefined pattern.
- The system validates the entered sequence.
- Green LED turns ON.
- Servo motor operates the unlocking mechanism.

### 2. Incorrect Pattern

- User enters an incorrect sequence.
- Pattern validation fails.
- Red LED turns ON.
- The locking mechanism remains secured.

## 📸 Project Gallery

Add your actual project photographs in this section.

<!-- Add your uploaded project image paths here -->

Suggested photographs:
- Complete Smart Lock Prototype
- Infineon MS2GO Development Kit
- TLE493D-P3B6 Magnetic Sensor Setup
- Correct Pattern Demonstration
- Incorrect Pattern Demonstration

## 💻 Technology Stack

| Category | Technology |
|---|---|
| Microcontroller | Infineon XMC1100 |
| Development Platform | Infineon MS2GO Kit |
| Programming Language | Embedded C |
| Magnetic Sensor | TLE493D-P3B6 |
| Communication Protocol | I2C |
| Actuator Control | PWM |
| Position Detection | Reference-based classification |
| Development Domain | Embedded Systems |

## 📚 Technical Skills Acquired

Through this project, we gained practical experience in:

- Embedded C Programming.
- Infineon XMC1100 Microcontroller.
- MS2GO Development Kit.
- I2C Communication Protocol.
- Register-Level Sensor Configuration.
- Sensor Interfacing and Calibration.
- 3D Magnetic Field Processing.
- Distance-Based Classification.
- Pattern Recognition Algorithms.
- GPIO and PWM Configuration.
- Servo Motor Interfacing.
- Hardware-Software Integration.
- Embedded System Debugging.

An important part of this project was understanding the implementation at both hardware and firmware levels rather than simply making the system work.

We studied the sensor datasheet, register configurations, initialization procedures, and the interaction between hardware and software to understand how every part of the system operates.

## 🚀 Future Improvements

- Integrating wireless connectivity for remote monitoring.
- Supporting multiple authentication patterns.
- Adding additional security mechanisms.
- Developing a mobile application for access monitoring.
- Improving recognition performance under different environmental conditions.

## 📂 Repository Structure

```text
smart-lock-system-using-pattern-recognition/
│
├── README.md
│
├── hardware/
│   ├── components_list.md
│   └── Images/
│
├── Documentation/
│   ├── project-report.pdf
│   ├── system-architecture.png
│   └── algorithm-flowchart.png
│
├── Results/
│   └── demonstration-video.md
│
├── LICENSE
└── .gitignore
```

*The complete Embedded C firmware is maintained separately in a private repository.*

## 🔒 Firmware Availability

The complete source code and detailed firmware implementation are maintained in a separate private repository.

This public repository focuses on the project overview, hardware architecture, technical approach, documentation, and demonstration.

## 👨‍💻 Project Information

**Project Title:** Smart Lock System Based on Magnetic Pattern Recognition

**Development Platform:** Infineon MS2GO Kit (XMC1100)

**Programming Language:** Embedded C

**Sensor:** TLE493D-P3B6 3D Magnetic Sensor

**Project Domain:** Embedded Systems | Sensor Interfacing | Pattern Recognition | Hardware Integration

**Project Type:** Student Development Project (SDP)

---

## Acknowledgement

This project provided practical experience in developing an embedded security application, from understanding sensor characteristics and register configurations to implementing real-time pattern recognition and actuator control.

**Built with curiosity, debugging, and hands-on embedded systems development.**

#EmbeddedSystems #EmbeddedC #Infineon #XMC1100 #SmartLock #SensorInterfacing #I2C #HardwareIntegration
