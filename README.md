# Hybrid Attendance System

## 📌 Project Overview

The **Hybrid Attendance System** is an automated attendance tracking and access control system designed to improve the efficiency, accuracy, and security of student attendance management.

The system integrates **RFID technology, fingerprint recognition, and IoT** using an ESP32 microcontroller. It allows students to record their attendance by scanning their RFID cards or fingerprints, eliminating the need for traditional manual attendance methods.

Attendance records are automatically stored in Google Sheets through Wi-Fi connectivity, allowing lecturers to monitor attendance data digitally and in real time.

In addition to attendance tracking, the system provides an access control feature for lecturers using an authorized RFID card to operate a servo motor that simulates opening and closing a door.

## ✨ Key Features

- **Fingerprint Authentication:** Allows students to verify their identity using fingerprint recognition.
- **RFID Authentication:** Supports RFID cards as an alternative attendance method.
- **Automated Attendance Recording:** Automatically records student identification, date, and time.
- **Cloud Database Integration:** Sends attendance records to Google Sheets using Wi-Fi and Google Apps Script.
- **LCD Display:** Provides instant feedback and displays attendance verification messages.
- **Lecturer Access Control:** Uses an authorized RFID card to control the door mechanism through a servo motor.
- **Real-Time Monitoring:** Allows lecturers to access attendance records through Google Sheets.

## ⚙️ How It Works

The system operates through the following process:

1. **System Initialization:** The ESP32 starts and initializes all connected hardware components.
2. **User Authentication:** Students scan their RFID cards or fingerprints to verify their identity.
3. **Identity Verification:** The ESP32 processes the scanned information and checks whether the credentials match the registered data.
4. **Attendance Recording:** Once authentication is successful, the system records the user's ID, date, and time.
5. **Cloud Synchronization:** The ESP32 sends the attendance information to Google Sheets through Wi-Fi using Google Apps Script.
6. **LCD Feedback:** The LCD displays a confirmation message such as "Attendance OK".
7. **Lecturer Access Control:** When an authorized lecturer scans their RFID card, the servo motor activates to simulate opening or closing the door.

The system continuously repeats this process, allowing multiple users to record their attendance.

## 🛠️ Hardware Components

| Component | Function |
|---|---|
| ESP32 | Main microcontroller that processes data and controls the system. |
| RC522 RFID Reader | Reads and verifies RFID cards. |
| R307 Fingerprint Sensor | Captures and verifies student fingerprints. |
| SG92R Servo Motor | Simulates the door opening and closing mechanism. |
| 16x2 I2C LCD | Displays authentication status and system messages. |
| Breadboard and Jumper Wires | Connects the hardware components. |

## 💻 Software and Technologies

- **Arduino IDE** – Used to write, compile, and upload code to the ESP32.
- **C++ / Arduino Programming** – Used to program the system's functionality.
- **Google Sheets** – Used to store and manage attendance records.
- **Google Apps Script** – Handles communication between the ESP32 and Google Sheets.
- **Wi-Fi Connectivity** – Enables the ESP32 to transmit attendance data to the cloud.

## 📊 Attendance Database

The system stores attendance information in Google Sheets with four main fields:

- **Date** – Date of attendance.
- **Time** – Time of attendance.
- **Type (RFID/FP)** – Authentication method used.
- **ID** – Unique user identification.

This allows lecturers to review, filter, and monitor attendance records conveniently.

## 🎯 Project Objectives

1. To identify and understand the main problems in traditional attendance management systems.
2. To develop an automated biometric attendance system integrating fingerprint recognition, RFID technology, and IoT features.
3. To evaluate the effectiveness of the proposed system through user feedback and testing.

## 🚀 Future Improvements

- Expand database storage capacity to support more users.
- Introduce advanced attendance reporting and data analysis.
- Improve fingerprint recognition reliability.
- Enhance hardware performance and system scalability.

## 👥 Project Information

- **Course:** CT125 Digital Technology
- **Project Group:** P11
- **Project Title:** Hybrid Attendance System
- **Semester:** Semester II (2025/2026)
