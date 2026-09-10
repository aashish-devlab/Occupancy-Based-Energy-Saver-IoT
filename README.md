# Occupancy-Based Energy Saver using IoT

An embedded IoT-based smart lighting system that automatically controls a 220V AC lighting load based on **human occupancy** and **ambient light conditions**.

The system uses an **ESP8266 NodeMCU (ESP-12E)** as the main controller, an **HC-SR501 PIR sensor** for motion/occupancy detection, a **GL5528 LDR** for ambient-light sensing, and a **5V active-LOW relay module** for controlling the AC lighting load.

The system also provides **remote monitoring and manual control through the Blynk IoT platform**.

---

## Project Overview

Unnecessary operation of lights in unoccupied or sufficiently bright spaces can lead to avoidable energy consumption.

This project implements an embedded control system that automatically operates a lighting load based on two primary conditions:

1. **Occupancy** — whether motion is detected in the monitored area.
2. **Ambient light** — whether the surrounding environment is sufficiently dark.

The ESP8266 reads the sensor inputs, processes the conditions according to the programmed control logic, and controls the relay accordingly.

Wi-Fi connectivity adds an IoT layer that allows the user to monitor sensor values and control the lighting system remotely through the Blynk platform.

---

## System Architecture

```text
                    ┌──────────────────┐
                    │   HC-SR501 PIR   │
                    │  Occupancy Input  │
                    └────────┬─────────┘
                             │
                             │ Digital
                             ▼
                    ┌──────────────────┐
                    │                  │
                    │     ESP8266      │
                    │     NodeMCU      │
                    │                  │
                    │  Embedded Logic  │
                    └───────┬──────────┘
                            │
             ┌──────────────┼──────────────┐
             │              │              │
             ▼              ▼              ▼
          ┌──────┐      ┌────────┐      ┌─────────┐
          │ LDR  │      │ Relay  │      │  Wi-Fi  │
          │Sensor│      │Control │      │         │
          └──────┘      └───┬────┘      └────┬────┘
                             │                │
                             ▼                ▼
                       ┌──────────┐     ┌────────────┐
                       │ 220V AC  │     │ Blynk IoT  │
                       │ Lighting │     │   Cloud    │
                       └──────────┘     └────────────┘
```

---

## Features

- Automatic lighting control based on occupancy
- Ambient-light-dependent lighting control
- PIR-based motion detection
- LDR-based ambient-light sensing
- Automatic and manual operating modes
- Manual lighting control through Blynk
- Real-time monitoring of PIR status
- Real-time monitoring of LDR readings
- Real-time relay-status monitoring
- Wi-Fi configuration using WiFiManager
- ESP8266-based embedded control
- Physical hardware prototype
- Hardware testing and debugging

---

## Hardware Components

| Component | Purpose |
|---|---|
| **ESP8266 NodeMCU (ESP-12E)** | Main microcontroller and Wi-Fi connectivity |
| **HC-SR501 PIR Motion Sensor** | Detects human motion/occupancy |
| **GL5528 LDR** | Measures ambient light level |
| **5V Relay Module (Active LOW)** | Controls the AC lighting load |
| **220V AC Bulb + Holder** | Lighting load |
| **5V, 3A DC Power Adapter** | Powers the low-voltage electronics |

---

## Software & Tools

- **Arduino IDE** — firmware development and programming
- **Embedded C/C++** — firmware implementation
- **Blynk IoT** — remote monitoring and control
- **WiFiManager** — Wi-Fi configuration
- **ESP8266 Arduino Core** — ESP8266 development
- **Proteus** — basic circuit simulation

---

## Embedded System

### ESP8266 NodeMCU

The ESP8266 is the central controller of the system.

Its main responsibilities are:

- Reading the PIR sensor
- Reading the LDR input
- Processing sensor conditions
- Determining the lighting state
- Controlling the relay
- Managing automatic/manual modes
- Maintaining Wi-Fi connectivity
- Communicating with Blynk
- Sending sensor and relay status to the IoT interface

---

## PIR Sensor

The **HC-SR501 PIR sensor** is used to detect motion in the monitored area.

The sensor provides a digital output to the ESP8266.

The firmware uses this signal as the occupancy input for the automatic lighting-control logic.

```text
HC-SR501 PIR
     │
     │ Digital Output
     ▼
ESP8266 GPIO
     │
     ▼
Occupancy Decision
```

---

## LDR Ambient-Light Sensor

A **GL5528 Light Dependent Resistor (LDR)** is used to measure ambient light.

The LDR is connected as part of a voltage-divider circuit, producing an analog voltage that can be read by the ESP8266.

The firmware compares the measured value against a configured threshold to determine whether the environment is considered sufficiently bright or dark.

```text
Ambient Light
      │
      ▼
     LDR
      │
      ▼
Voltage Divider
      │
      ▼
ESP8266 Analog Input
      │
      ▼
Light-Level Evaluation
```

---

## Relay Control

A **5V active-LOW relay module** is used to switch the lighting load.

The ESP8266 controls the relay through a GPIO output.

The relay acts as the interface between the low-voltage embedded controller and the switched lighting circuit.

```text
ESP8266 GPIO
      │
      ▼
Relay Module
      │
      ▼
220V AC Lighting Load
```

---

## Operating Modes

The system provides two primary operating modes.

### Automatic Mode

In automatic mode, the ESP8266 determines whether the light should be switched ON or OFF based on sensor inputs.

The general control logic is:

```text
                 ┌──────────────┐
                 │ Read PIR     │
                 └──────┬───────┘
                        │
                        ▼
                Motion Detected?
                   /          \
                 NO            YES
                 │              │
                 ▼              ▼
             Light OFF      Read LDR
                                │
                                ▼
                         Environment Dark?
                            /         \
                          NO           YES
                          │             │
                          ▼             ▼
                      Light OFF      Light ON
```

The system therefore avoids activating the lighting load when sufficient ambient light is available.

---

### Manual Mode

Manual mode allows the user to control the lighting state through the Blynk interface.

This provides an override mechanism when the user needs to control the lighting independently of the automatic sensor-based operation.

---

## IoT Functionality

The ESP8266 connects to the **Blynk IoT platform** through Wi-Fi.

The Blynk interface provides:

- Manual light control
- Automatic/manual mode selection
- PIR status monitoring
- LDR value monitoring
- Relay status monitoring

The IoT layer complements the local embedded control system by providing remote monitoring and control.

---

## Wi-Fi Configuration

The project uses **WiFiManager** for Wi-Fi configuration.

This avoids permanently hard-coding a specific Wi-Fi network into the firmware.

When configuration is required, the ESP8266 can provide a configuration interface through WiFiManager, allowing the device to be connected to the required wireless network without modifying the source code.

---

## Firmware Architecture

The firmware follows a basic **Sensor → Processing → Actuator** architecture.

```text
┌───────────────────────────────┐
│         SENSOR INPUTS         │
│                               │
│   HC-SR501 PIR     GL5528 LDR │
└───────────────┬───────────────┘
                │
                ▼
┌───────────────────────────────┐
│        ESP8266 FIRMWARE       │
│                               │
│ • Sensor reading              │
│ • Occupancy evaluation        │
│ • Ambient-light evaluation    │
│ • Control logic               │
│ • Mode management             │
│ • Timing logic                │
│ • Relay control               │
│ • Blynk communication         │
└───────────────┬───────────────┘
                │
                ▼
        ┌──────────────┐
        │ Relay Module │
        └──────┬───────┘
               │
               ▼
        ┌──────────────┐
        │ AC Lighting  │
        └──────────────┘
```

---

## Control Logic

The automatic lighting decision is based on occupancy and ambient-light conditions.

The simplified logic can be represented as:

```text
IF system_mode == AUTOMATIC:

    Read PIR
    Read LDR

    IF motion detected AND environment is dark:
        Turn light ON
    ELSE:
        Turn light OFF
```

The firmware also incorporates motion/timing logic to prevent unnecessary rapid changes in the lighting state when the PIR detection state changes.

In manual mode, the lighting state can instead be controlled through the Blynk interface.

---

## Hardware Connections

The major hardware connections are:

```text
HC-SR501 PIR
     │
     └──────────► ESP8266 Digital GPIO

GL5528 LDR
     │
     └──────────► ESP8266 Analog Input

ESP8266 GPIO
     │
     └──────────► Relay Module Input

Relay Contacts
     │
     └──────────► 220V AC Lighting Load
```

Refer to the circuit diagram included in the repository for the exact connections and pin assignments.

---

## Source Code

The main firmware is located in:

```text
firmware/
└── esp8266_smart_light.ino
```

The firmware is written in **Embedded C/C++** and is intended to be compiled and uploaded using the Arduino IDE.

### Main Dependencies

- ESP8266 Arduino Core
- Blynk library
- WiFiManager library

### Configuration

Blynk authentication/configuration values should be configured locally before uploading the firmware.

**Do not commit private credentials, authentication tokens, or passwords to the repository.**

---

## Testing

The project was implemented as a **physical hardware prototype** and tested using the ESP8266, PIR sensor, LDR, relay module, and lighting load.

Testing covered the following areas:

### PIR Sensor Testing

- Verified that the PIR sensor produces the expected digital response when motion is detected.
- Tested the response of the embedded controller to the PIR signal.

### LDR Testing

- Tested the LDR response under different ambient-light conditions.
- Verified that the ESP8266 receives the corresponding analog input.
- Tested the configured light-level threshold.

### Relay Testing

- Verified that the ESP8266 can control the active-LOW relay module.
- Tested switching of the connected lighting load.

### Automatic Mode Testing

- Tested lighting behavior under different combinations of occupancy and ambient-light conditions.
- Verified that the control logic responds to sensor inputs.

### Manual Mode Testing

- Tested manual lighting control through the Blynk interface.
- Verified switching between automatic and manual modes.

### IoT Testing

- Tested Wi-Fi connectivity.
- Verified communication between the ESP8266 and Blynk.
- Tested remote monitoring of sensor and relay states.

---

## Prototype Working Flow

The complete system operates approximately as follows:

```text
             Power ON
                │
                ▼
       Initialize ESP8266
                │
                ▼
       Configure Wi-Fi
                │
                ▼
       Connect to Blynk
                │
                ▼
        Read Sensor Data
          /           \
         /             \
       PIR             LDR
        │               │
        └───────┬───────┘
                ▼
        Process Conditions
                │
                ▼
       Determine Light State
                │
                ▼
          Control Relay
                │
                ▼
          AC Light ON/OFF
                │
                ▼
       Update Blynk Status
                │
                ▼
             Repeat
```

---

## Development Process

The project was developed as an individual hands-on embedded project.

The development process included:

1. Identifying the problem of unnecessary lighting operation.
2. Selecting the ESP8266 as the main controller.
3. Selecting PIR sensing for occupancy detection.
4. Selecting an LDR for ambient-light measurement.
5. Designing the sensor interfaces.
6. Implementing relay control.
7. Developing the ESP8266 firmware.
8. Implementing automatic lighting logic.
9. Implementing automatic/manual operating modes.
10. Integrating Blynk IoT functionality.
11. Implementing Wi-Fi configuration using WiFiManager.
12. Assembling the physical prototype.
13. Testing the hardware and firmware.
14. Debugging and refining the system.

---

## My Contribution

This is an **individual project**.

My contribution includes:

- System concept and design
- Hardware component selection
- Sensor interfacing
- ESP8266 firmware development
- PIR sensor integration
- LDR sensor integration
- Relay-control implementation
- Automatic lighting-control logic
- Automatic/manual mode implementation
- Blynk IoT integration
- Wi-Fi configuration using WiFiManager
- Physical prototype assembly
- Hardware and firmware testing
- Debugging
- Project documentation

---

## Limitations

The current implementation is a **working prototype** rather than a production-ready commercial product.

Current limitations include:

- PIR detection is motion-based and does not provide exact human counting.
- LDR readings depend on sensor placement and surrounding lighting conditions.
- The ambient-light threshold requires appropriate calibration for the installation environment.
- Remote Blynk functionality depends on network availability.
- The current prototype does not use a dedicated custom PCB.
- The AC switching section requires proper enclosure, protection, insulation, and component selection for real-world deployment.
- The current system does not directly measure electrical energy consumption.

---

## Future Improvements

Potential improvements include:

- Designing a dedicated PCB for the complete system
- Adding electrical protection and a production-grade enclosure
- Adding current and power measurement
- Recording actual energy consumption
- Adding energy-consumption analytics through the IoT platform
- Improving occupancy detection using additional sensing technologies
- Adding configurable sensor thresholds through the IoT interface
- Adding local fallback operation when cloud connectivity is unavailable
- Adding fault detection and diagnostics
- Optimizing firmware for lower power consumption
- Developing a more robust production-oriented AC switching stage

---

## PCB Development

The current project was developed and tested as a prototype using discrete modules and does **not** claim to be a completed custom PCB design.

A future development stage would involve creating a dedicated PCB containing:

- ESP8266 module
- Sensor interfaces
- Relay driver/interface
- Power regulation
- Protection circuitry
- Required connectors and programming interface

The PCB stage would include schematic capture, PCB layout, design-rule checking, and fabrication/testing.

---

## Safety Warning

> **WARNING: This project involves a 220V AC electrical load.**

The AC portion of the project can cause serious injury or death if handled incorrectly.

For physical implementation:

- Use appropriate insulation and enclosure.
- Use components rated for the intended voltage and current.
- Provide suitable electrical protection.
- Maintain appropriate separation between low-voltage electronics and mains wiring.
- Never work on an energized AC circuit.
- Do not touch exposed mains connections.
- Testing of mains wiring should be performed by a suitably qualified or experienced person.

The project is primarily intended as an **embedded-system prototype and technical demonstration**.

---

## Repository Structure

```text
Occupancy-Based-Energy-Saver-IoT/
│
├── firmware/
│   └── esp8266_smart_light.ino
│
├── hardware/
│   └── ...
│
├── images/
│   └── ...
│
├── docs/
│   └── ...
│
└── README.md
```

---

## Project Status

**Status: Completed Physical Prototype**

The system has been physically assembled and tested using the ESP8266, PIR sensor, LDR, relay module, and lighting load.

The current implementation demonstrates:

- Embedded sensor interfacing
- Microcontroller-based decision making
- Actuator/relay control
- IoT connectivity
- Remote monitoring
- Manual override
- Automatic lighting control

Future development can focus on dedicated PCB design, power measurement, improved occupancy sensing, electrical protection, and production-oriented hardware.

---

## Author

**Aashish Kumar**

B.Tech – Electronics & Communication  
IMS Engineering College, Ghaziabad

GitHub: [aashish-devlab](https://github.com/aashish-devlab)
