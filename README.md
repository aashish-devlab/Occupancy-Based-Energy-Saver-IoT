# Occupancy-Based Energy Saver using IoT

An IoT-based smart lighting system that automatically controls a 220V AC bulb
based on human presence and ambient light using ESP8266, PIR sensor, and LDR,
with manual override and monitoring via Blynk cloud platform.

## Features
- Automatic light ON/OFF based on occupancy
- Ambient light detection using LDR
- Manual override via Blynk mobile app
- Auto/Manual mode switching
- Real-time PIR, LDR, and relay status monitoring
- WiFi reconfiguration using WiFiManager

## Hardware Components
- ESP8266 NodeMCU (ESP-12E)
- HC-SR501 PIR Motion Sensor
- GL5528 LDR
- 5V Relay Module (Active LOW)
- 220V AC Bulb with Holder
- 5V, 3A DC Power Adapter

## Software & Tools
- Arduino IDE
- Blynk IoT Platform
- WiFiManager Library
- Proteus (for basic simulation)

## Working Principle
1. PIR sensor detects human motion.
2. LDR checks ambient light condition.
3. If motion is detected and environment is dark, relay switches ON the bulb.
4. Light remains ON while motion is present.
5. User can override automation via Blynk app.

## Safety Warning
This project involves 220V AC. Proper insulation, fuses, and supervision
are mandatory during hardware implementation.

## Author
Aashish Kumar  
B.Tech – Electronics & Communication  
IMS Engineering College, Ghaziabad