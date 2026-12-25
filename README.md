🔐 Smart Lock System Using Magnetic Pattern Recognition

An Embedded Systems Project Using Infineon MS2GO Kit

📌 Project Overview

This project focuses on designing and implementing a smart lock system based on magnetic pattern recognition using the Infineon MS2GO Development Kit (XMC1100) and TLE493D-P3B6 3D Magnetic Sensor.

Unlike traditional password-based locking systems, this project uses a permanent magnet as an input device. The user creates a predefined pattern by moving the magnet over a 3×3 grid.

The magnetic sensor captures X, Y, and Z magnetic field values, which are processed by the XMC1100 microcontroller to identify the corresponding grid positions.

If the entered pattern matches the stored password, the system unlocks using a servo motor. Otherwise, access is denied.

🎯 Project Objectives

- Develop a sensor-based smart locking mechanism.
- Implement magnetic-field-based pattern recognition.
- Interface the TLE493D-P3B6 sensor with the XMC1100 microcontroller.
- Develop embedded firmware using Embedded C.
- Implement reliable position detection and pattern validation.
- Control a servo motor for locking and unlocking operations.

🛠️ Hardware Components

Component| Purpose
Infineon MS2GO Kit (XMC1100)| Main microcontroller platform
TLE493D-P3B6| 3D magnetic field sensing
SG90 Servo Motor| Locking and unlocking mechanism
Permanent Magnet| Pattern input device
Green LED| Successful authentication
Red LED| Authentication failure

⚙️ System Architecture

The system follows this working sequence:

1. Magnetic Input: The user moves a permanent magnet over a 3×3 grid.
2. Sensor Data Acquisition: The TLE493D-P3B6 measures magnetic field values along X, Y, and Z axes.
3. Data Processing: The XMC1100 reads and processes the sensor measurements.
4. Position Detection: The measured magnetic field is compared with calibrated reference points.
5. Pattern Recognition: The detected grid positions are checked against the stored password.
6. Access Control: The servo motor unlocks the system if the pattern is correct.

🧠 Pattern Recognition Algorithm

One of the major challenges in this project was accurately identifying the magnet's position over the 3×3 grid.

Instead of using only nine reference points, we implemented a 25-reference-point recognition approach.

The reference points include:

- 9 grid cell reference positions.
- 12 edge midpoint reference positions.
- 4 block centre reference positions.

Recognition Method

The sensor provides three-dimensional magnetic field measurements:

- X-axis
- Y-axis
- Z-axis

The Euclidean distance is calculated between the current sensor reading and each calibrated reference point.

Distance formula:

D = √[(X - Xref)² + (Y - Yref)² + (Z - Zref)²]

The nearest valid reference is identified based on the calculated distance and acceptance conditions.

Additional Validation Techniques

- Reference-based distance classification.
- Separate acceptance conditions for cells and transition points.
- Idle magnetic field detection to identify the absence of a magnet.
- Consecutive reading confirmation to reduce false detections.
- Smoothing of sensor measurements.
- Validation of transitions between grid positions.

Pattern Validation Rules

- The system supports a 3×3 grid.
- Only valid neighbouring movements are accepted.
- A two-cell jump is allowed only when the intermediate cell has already been visited.
- Previously visited cells cannot be counted again.
- Pattern entry must be completed within the configured time limit.
- The maximum pattern length is nine positions.

🔌 Embedded Software Implementation

The firmware was developed using Embedded C on the Infineon MS2GO platform.

The implementation involved:

- Sensor initialization and configuration.
- Understanding and configuring sensor registers.
- I2C communication.
- Reading and processing magnetic field data.
- Reference calibration.
- Distance calculation and position classification.
- Pattern sequence validation.
- GPIO-based LED control.
- PWM-based servo motor control.

An important part of this project was understanding the actual implementation rather than simply using ready-made code. We studied the sensor datasheet, register configurations, initialization procedures, and the purpose of individual code sections to understand how the hardware and firmware interact.

🔄 System Working Flow

       Start System
            |
            v
    Initialize XMC1100
            |
            v
    Initialize Magnetic Sensor
            |
            v
    Read X, Y, Z Values
            |
            v
    Detect Magnet Position
            |
            v
    Identify Grid Position
            |
            v
    Validate Pattern Sequence
            |
            v
    Compare With Stored Pattern
            |
       +----+----+
       |         |
     Correct   Incorrect
       |         |
       v         v
   Green LED   Red LED
       |         |
       v         v
   Unlock     Deny Access
   (Servo)

🔓 Project Demonstration

The system supports two authentication scenarios:

1. Correct Pattern

- The user enters the predefined pattern.
- The system validates the sequence.
- Green LED turns ON.
- Servo motor rotates to unlock the system.

2. Incorrect Pattern

- The user enters an incorrect sequence.
- Pattern validation fails.
- Red LED turns ON.
- The lock remains secured.

📚 Technical Skills Learned

Through this project, we gained practical experience in:

- Embedded C Programming
- Infineon XMC1100 Microcontroller
- Infineon MS2GO Development Kit
- TLE493D-P3B6 3D Magnetic Sensor
- I2C Communication Protocol
- Register-Level Configuration
- Sensor Interfacing and Calibration
- 3D Magnetic Field Processing
- Pattern Recognition Algorithms
- Distance-Based Classification
- GPIO and PWM Configuration
- Servo Motor Interfacing
- Hardware and Software Integration
- Embedded System Debugging

🚀 Future Improvements

- Integrating wireless connectivity for remote monitoring.
- Adding multiple user authentication patterns.
- Implementing additional security mechanisms.
- Developing a mobile application for access monitoring.
- Optimizing recognition accuracy under different environmental conditions.

👨‍💻 Project Information

Project Title: Design a Smart Lock System Based on Pattern Recognition Using Infineon 3D Position Sensor and PSoC 6 MCU.

Development Platform: Infineon MS2GO Kit (XMC1100)

Programming Language: Embedded C

Sensor: TLE493D-P3B6 3D Magnetic Sensor

Project Domain: Embedded Systems | Sensor Interfacing | Pattern Recognition | Hardware Integration

Project Type: Student Development Project (SDP)

---

Acknowledgement

This project helped us understand how embedded systems work at both hardware and firmware levels, from sensor register configuration and data acquisition to algorithm development and actuator control.

We believe in understanding every part of the implementation, not just making the system work.

#EmbeddedSystems #EmbeddedC #Infineon #XMC1100 #SmartLock #SensorInterfacing #I2C #HardwareIntegration
