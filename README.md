# ESP32-S3 Wireless Hand Glove Keyboard

### A Dual-Controller Wearable Keyboard Using Touch Sensors, UART, Wi-Fi and USB HID

<p align="center">
  <strong>A wearable wireless keyboard designed to convert finger-touch inputs into real-time computer keyboard events.</strong>
</p>

---

## 1. Project Overview

The **ESP32-S3 Wireless Hand Glove Keyboard** is an embedded-systems project that implements a wearable keyboard using two ESP32-S3 microcontroller boards configured in a Master–Slave architecture.

The system uses touch sensors positioned across both gloves to detect individual key inputs. Each sensor is assigned a corresponding keyboard character, number, symbol or special function.

The two ESP32-S3 boards communicate through UART. The Master controller collects its own inputs, receives events from the Slave controller and processes the combined keyboard events.

The system supports two computer communication methods:

- **Wireless Mode:** Wi-Fi Access Point and TCP communication, with a Python-based PC receiver using `pynput`.
- **Wired Mode:** USB HID keyboard communication directly through the ESP32-S3.

The firmware also includes automatic switching between USB and Wi-Fi output modes.

This project explores wearable computing, embedded communication, wireless human–computer interaction and custom keyboard development.

## 2. Project Objectives

- Develop a wearable keyboard using touch sensors.
- Implement a dual-controller architecture using ESP32-S3 boards.
- Establish communication between controllers through UART.
- Support wireless keyboard operation through Wi-Fi.
- Implement direct USB HID keyboard functionality.
- Develop custom key mappings for both hands.
- Support letters, numbers, symbols and special keyboard functions.
- Explore alternative human–computer interaction methods.

## 3. Key Features

| Feature | Description |
|---|---|
| Dual ESP32-S3 Architecture | Two independent controllers for both hands |
| Touch-Based Input | Finger-touch sensors generate keyboard inputs |
| UART Communication | Transfers key events between Master and Slave |
| Wi-Fi Access Point | Master creates its own wireless network |
| TCP Communication | Transfers keyboard events to the PC |
| Python Receiver | Uses `pynput` to generate computer keyboard events |
| USB HID Support | Direct wired keyboard operation |
| Automatic Output Switching | Switches between USB and Wi-Fi operation |
| Custom Key Mapping | Letters, numbers, symbols and special keys |
| Modifier Keys | Ctrl, Shift, Alt and Caps Lock |
| Navigation Keys | Arrow keys, Tab and Esc |

## 4. System Architecture

The project consists of three major components:

1. Right-Hand Controller – Master ESP32-S3.
2. Left-Hand Controller – Slave ESP32-S3.
3. Computer – Receives keyboard events through Wi-Fi or USB.

### Architecture Diagram

```text
          LEFT-HAND GLOVE
                 |
           Touch Sensors
                 |
                 v
          ESP32-S3 SLAVE
                 |
                 |
            UART SERIAL
                 |
                 v
          ESP32-S3 MASTER
                 |
          +------+------+
          |             |
       USB HID        Wi-Fi AP
          |             |
          |          TCP Server
          |             |
          v             v
       COMPUTER      Python Receiver
                     (pynput)
          |             |
          +------+------+
                 |
          KEYBOARD INPUT
```

### 4.1 Master Controller – Right Hand

The Master ESP32-S3 performs the main processing and output operations.

Responsibilities:

- Reads right-hand touch sensor inputs.
- Receives keyboard events from the Slave through UART.
- Processes keyboard press, release and character events.
- Creates a Wi-Fi Access Point.
- Runs a TCP keyboard server on port 3333.
- Supports direct USB HID keyboard output.
- Automatically selects the appropriate output mode.

### 4.2 Slave Controller – Left Hand

The Slave ESP32-S3 handles the left-hand touch sensor inputs.

Responsibilities:

- Reads left-hand touch sensor states.
- Detects key press and release events.
- Applies sensor debouncing.
- Generates structured UART packets.
- Transmits keyboard events to the Master controller.

## 5. Hardware Components

| Component | Quantity | Purpose |
|---|---:|---|
| ESP32-S3 N16R8 | 2 | Master and Slave controllers |
| TTP223 Touch Sensors | As required | Finger-touch input detection |
| Connecting Wires | As required | Electrical connections |
| Glove Material | 2 | Wearable mounting structure |
| Breadboard / Perfboard | As required | Circuit assembly |
| USB Cable | As required | Programming and wired operation |
| Computer / Laptop | 1 | Keyboard output destination |

## 6. GPIO Pin Configuration

The following mappings are taken from the published Master and Slave Arduino firmware.

### 6.1 Master – Right-Hand GPIO Mapping

**Letter Keys**

| GPIO | Key |
|---:|:---:|
| 15 | T |
| 16 | G |
| 17 | B |
| 4 | Y |
| 5 | H |
| 6 | N |
| 1 | U |
| 2 | J |
| 42 | M |
| 40 | I |
| 39 | K |
| 38 | O |
| 37 | L |
| 41 | P |

**Number and Symbol Keys**

| GPIO | Key |
|---:|:---:|
| 46 | 9 |
| 9 | 6 |
| 35 | 7 |
| 45 | 4 |
| 48 | 1 |
| 21 | 8 |
| 13 | 5 |
| 36 | 2 |
| 10 | 3 |
| 11 | 0 |
| 47 | - |
| 14 | = |
| 12 | . |

**Special Function Keys**

| GPIO | Function |
|---:|---|
| 8 | Enter |
| 18 | Backspace |
| 7 | Windows |
| 3 | Slash / Asterisk |

### 6.2 Slave – Left-Hand GPIO Mapping

**Letter Keys**

| GPIO | Key |
|---:|:---:|
| 15 | Q |
| 16 | A |
| 17 | Z |
| 4 | W |
| 5 | S |
| 6 | X |
| 1 | E |
| 2 | D |
| 42 | C |
| 40 | R |
| 39 | F |
| 38 | V |

**Modifier and Function Keys**

| GPIO | Function |
|---:|---|
| 18 | Ctrl |
| 7 | Shift |
| 3 | Shift / Alternate |
| 41 | Caps Lock |
| 37 | Alt |
| 36 | Space |
| 47 | Tab |
| 14 | Esc |

**Arrow Keys**

| GPIO | Function |
|---:|---|
| 10 | Up |
| 11 | Left |
| 12 | Down |
| 13 | Right |

**Symbol Keys**

| GPIO | Symbol |
|---:|:---:|
| 46 | \ |
| 9 | / |
| 35 | [ |
| 45 | ; |
| 48 | , |
| 21 | ] |
| 8 | ' |
| 19 | . |

**Note:** The GPIO mappings above represent the firmware assignments. Verify the sensor wiring against the actual assembled hardware before operation.

## 7. UART Communication

UART is used for communication between the two ESP32-S3 controllers.

### UART Configuration

| Parameter | Configuration |
|---|---|
| Communication | UART |
| Hardware Serial | Serial1 |
| Baud Rate | 115200 |
| Data Format | 8N1 |
| TX GPIO | 43 |
| RX GPIO | 44 |
| Packet Start | 0xAA |

### Connection Between Boards

| Master ESP32-S3 | Slave ESP32-S3 |
|---|---|
| RX GPIO 44 | TX GPIO 43 |
| TX GPIO 43 | RX GPIO 44 |
| GND | GND |

The firmware uses the Slave as the event transmitter and the Master as the event receiver.

### UART Packet Structure

The Slave transmits structured packets containing:

| Field | Description |
|---|---|
| Start Byte | Packet identification (0xAA) |
| Type | Event type |
| Code | Character or key code |
| State | Key state |
| Checksum | Validation using XOR |

The firmware supports three event types:

- `W` – Character write event.
- `P` – Key press event.
- `R` – Key release event.

The Master receives and processes these packets before forwarding the corresponding keyboard events.

## 8. Wireless Communication – Wi-Fi and TCP

The Master ESP32-S3 operates as a Wi-Fi Access Point.

It creates a wireless network that allows the computer to connect directly to the controller.

### Wireless Configuration

| Parameter | Value |
|---|---|
| Wi-Fi Mode | Access Point |
| SSID | ESP32-S3-Keyboard |
| TCP Port | 3333 |
| Communication | TCP |
| PC Receiver | Python |

The actual Wi-Fi password is configured in the Master firmware. Set a new strong password before using or sharing the firmware.

### Python Keyboard Receiver

The computer uses a Python-based receiver to accept keyboard events over TCP.

The receiver uses the `pynput` library to translate received events into operating-system keyboard inputs.

**Important:** The Python receiver is a separate PC-side software component. It is not included in the two Arduino firmware files currently published in this repository.

## 9. USB HID Operation

The project also supports direct wired keyboard functionality through the ESP32-S3 USB interface.

The Master firmware uses:

- `USB.h`
- `USBHIDKeyboard.h`

The firmware monitors USB events and updates its output mode.

When USB is connected, the system selects USB HID operation. When USB is disconnected, the system selects Wi-Fi operation.

This provides two different ways to interact with a computer without changing the basic glove input architecture.

## 10. Software Requirements

### Development Environment

- Arduino IDE 2.x
- ESP32 Arduino Board Package
- ESP32-S3 board configuration
- Python 3.x for wireless PC-side operation

### Arduino Libraries and Headers

| Library / Header | Purpose |
|---|---|
| Arduino.h | Core Arduino functionality |
| USB.h | USB device interface |
| USBHIDKeyboard.h | USB keyboard HID |
| WiFi.h | Wi-Fi Access Point and TCP communication |
| HardwareSerial | UART communication |

The Arduino and ESP32 headers are supplied through the ESP32 Arduino core.

### Python Dependency

Install the PC-side keyboard event library:

```bash
pip install pynput
```

The Python receiver script must also be available on the computer.

## 11. Working Procedure

### Step 1 – Hardware Assembly

Mount the touch sensors on the gloves and connect them to their corresponding ESP32-S3 GPIO pins.

### Step 2 – Controller Configuration

Configure one ESP32-S3 as the Master and the other as the Slave.

### Step 3 – UART Connections

Connect the Master and Slave using crossed TX/RX connections and a common ground.

### Step 4 – Firmware Upload

Upload the Master firmware to the right-hand controller.

Upload the Slave firmware to the left-hand controller.

### Step 5 – Power the Controllers

Power both boards and verify their operation.

### Step 6 – Wireless Setup

Connect the computer to the Wi-Fi Access Point created by the Master.

### Step 7 – Start Python Receiver

Run the PC-side Python receiver and establish its TCP connection to the Master on port 3333.

### Step 8 – Test Keyboard Inputs

Touch the corresponding sensors and verify that the mapped characters and special keys appear on the computer.

### Step 9 – USB HID Testing

Connect the Master to the computer through USB and verify the direct keyboard output mode.

## 12. Circuit Diagram

### Master–Slave Connection

```text
       ESP32-S3 MASTER
       +-------------+
       |             |
       | RX - GPIO44 | <----- TX GPIO43
       | TX - GPIO43 | -----> RX GPIO44
       | GND         | ------- GND
       +-------------+
               |
          UART LINK
               |
       +-------------+
       |             |
       | ESP32-S3    |
       | SLAVE       |
       +-------------+
```

### Touch Sensor Connection

Each touch sensor is connected to its assigned GPIO input and the appropriate power and ground connections.

**Electrical note:** Follow the voltage requirements of the sensor modules and ensure that the sensor outputs are compatible with ESP32-S3 GPIO inputs.

An actual circuit schematic should be added to the repository when available.

## 13. Project Images and Demonstration

Add actual project photographs and circuit images to the repository.

Recommended folder structure:

```text
ESP32-S3-Wireless-Hand-Glove-Keyboard/
│
├── master_key_code.ino
├── slave_key_code.ino
├── README.md
│
└── images/
    ├── project-overview.jpg
    ├── right-hand-glove.jpg
    ├── left-hand-glove.jpg
    ├── esp32-s3-connection.jpg
    ├── circuit-diagram.png
    └── working-demonstration.gif
```

Once the photographs are uploaded, display them using:

```markdown
![Project Overview](images/project-overview.jpg)

![Right Hand Glove](images/right-hand-glove.jpg)

![Left Hand Glove](images/left-hand-glove.jpg)

![Circuit Diagram](images/circuit-diagram.png)
```

## 14. Applications

- Teachers and lecturers – wireless presentation and classroom control.
- AR/VR developers – wearable human–computer interaction experiments.
- Robotics developers – wireless command input for robotic prototypes.
- Embedded systems developers – wearable input device development.
- Assistive technology research – alternative computer input interfaces.

## 15. Future Enhancements

- Improved ergonomic glove design.
- Optimized sensor placement.
- Enhanced typing accuracy.
- Improved wireless communication reliability.
- Reduced power consumption.
- Better input response and sensor calibration.
- Expanded keyboard layouts and customization.

## 16. Learning Outcomes

This project provides practical experience in:

- ESP32-S3 embedded programming.
- Master–Slave architecture.
- UART serial communication.
- Wi-Fi Access Point configuration.
- TCP client-server communication.
- USB HID implementation.
- Python-based keyboard event handling.
- Touch sensor integration.
- Hardware-software integration.
- Wearable Human–Computer Interaction.

## 17. Contributors and Acknowledgements

**Project Team**

- Riyaz Shaik
- Vinay Reddy
- Franklin Kantha

Special thanks to Beeram Viswateja Reddy, our mentors and fellow electronics enthusiasts for their support, encouragement and valuable guidance throughout the project.

## 18. Project Information

| Category | Details |
|---|---|
| Project | ESP32-S3 Wireless Hand Glove Keyboard |
| Microcontroller | 2 × ESP32-S3 N16R8 |
| Input Method | Touch Sensors |
| Inter-controller Communication | UART |
| Wireless Communication | Wi-Fi and TCP |
| Wired Communication | USB HID |
| PC Receiver | Python with pynput |
| Development Environment | Arduino IDE |
| Project Type | Embedded Systems / Wearable Technology |
| Status | Experimental Prototype |

---

**Developed as an engineering project exploring wearable keyboard technology and alternative wireless human–computer interaction systems.**

