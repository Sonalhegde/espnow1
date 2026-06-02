# Smart Waste Bin Access Control System using ESP-NOW

## Project Overview

This project implements a Smart Waste Bin Access Control System using ESP32 microcontrollers and ESP-NOW wireless communication. The system ensures that only authorized users can access the smart waste bin through RFID-based authentication.

When an RFID card is scanned at the Access Control Unit, the RFID information is verified. Based on the authentication result, an ESP-NOW message is transmitted wirelessly to the Smart Bin ESP32. The Smart Bin then displays the access status on its OLED display and performs the corresponding action.

---

## Objectives

* Implement secure waste bin access using RFID authentication.
* Establish wireless communication between ESP32 devices using ESP-NOW.
* Display real-time access status on an OLED display.
* Eliminate the need for Wi-Fi routers or internet connectivity.
* Demonstrate low-latency communication suitable for IoT applications.

---

## System Architecture

```text
+--------------------+
|  RFID Access Unit  |
|      ESP32         |
+--------------------+
          |
          | ESP-NOW
          |
          V
+--------------------+
| Smart Waste Bin    |
| ESP32 + OLED       |
+--------------------+
```

---

## Hardware Components

### Access Control Unit

* ESP32 Development Board
* RFID Reader (MFRC522)
* RFID Tags/Cards
* Jumper Wires
* Power Supply

### Smart Waste Bin Unit

* ESP32 Development Board
* OLED Display (SH1106/SSD1306)
* Servo Motor (Optional)
* Moisture Sensor (Optional)
* Ultrasonic Sensor (Optional)
* Power Supply

---

## Communication Protocol

### ESP-NOW

ESP-NOW is a proprietary peer-to-peer wireless communication protocol developed by Espressif for ESP32 and ESP8266 devices.

### Advantages

* No Wi-Fi router required
* No internet connectivity required
* Low latency communication
* Low power consumption
* Simple implementation
* Supports multiple ESP32 devices

---

## Working Principle

### Step 1: RFID Authentication

The user presents an RFID card to the Access Control Unit.

### Step 2: Verification

The ESP32 verifies whether the RFID card is authorized.

### Step 3: ESP-NOW Transmission

The Access Control ESP32 sends a wireless message to the Smart Bin ESP32.

Example messages:

#### Access Granted

```text
deviceID = 2
command = 1
```

#### Access Denied

```text
deviceID = 2
command = 0
```

### Step 4: Smart Bin Response

The Smart Bin receives the ESP-NOW packet and updates the OLED display.

#### Granted

```text
ACCESS
GRANTED
```

#### Denied

```text
ACCESS
DENIED
```

### Step 5: Optional Actions

Upon successful authentication:

* Open Servo Lid
* Enable Waste Disposal
* Log User Activity
* Trigger Additional Sensors

---

## Data Packet Structure

```cpp
typedef struct {
    int deviceID;
    int command;
} Message;
```

### Packet Definitions

| Device ID | Description             |
| --------- | ----------------------- |
| 1         | Obstacle Detection Unit |
| 2         | Access Control Unit     |

### Commands

| Command | Meaning        |
| ------- | -------------- |
| 1       | Access Granted |
| 0       | Access Denied  |

---

## Software Requirements

* Visual Studio Code
* PlatformIO Extension (Optional)
* Arduino IDE
* ESP32 Board Package
* ESP-NOW Library (Built-in)
* MFRC522 Library
* Adafruit GFX Library
* Adafruit SH110X Library

---

## ESP32 Pin Configuration

### RFID Module (MFRC522)

| RFID Pin | ESP32 Pin |
| -------- | --------- |
| SDA      | GPIO 5    |
| SCK      | GPIO 18   |
| MOSI     | GPIO 23   |
| MISO     | GPIO 19   |
| RST      | GPIO 22   |
| GND      | GND       |
| 3.3V     | 3.3V      |

### OLED Display

| OLED Pin | ESP32 Pin |
| -------- | --------- |
| SDA      | GPIO 21   |
| SCL      | GPIO 22   |
| VCC      | 3.3V      |
| GND      | GND       |

---

## Project Features

* RFID-Based Authentication
* Wireless ESP-NOW Communication
* Real-Time OLED Status Display
* Low Power Operation
* Router-Free Communication
* Expandable Architecture
* Secure Access Management

---

## Future Enhancements

* User Database Management
* Waste Classification System
* Cloud Connectivity
* Mobile Application Integration
* Usage Analytics Dashboard
* Smart Bin Monitoring
* Automated Lid Control
* Notification System

---

## Applications

* Smart Campuses
* Smart Cities
* Corporate Offices
* Public Waste Management
* Educational Institutions
* Industrial Waste Monitoring

---

## Conclusion

The Smart Waste Bin Access Control System demonstrates the integration of RFID authentication and ESP-NOW communication for secure and efficient waste management. The system enables real-time wireless communication between multiple ESP32 devices while maintaining low power consumption and eliminating the need for conventional networking infrastructure.
