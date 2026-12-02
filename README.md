# Dual-Sensor Intrusion Detection System using ESP8266

A real-time intrusion detection system combining infrared beam interruption sensing and piezoelectric vibration detection using two ESP8266 NodeMCU boards.

## Overview

The system uses two ESP8266 microcontrollers to independently monitor two types of intrusion events:

- **Infrared beam detection:** Detects interruption of an invisible IR beam using an IR LED and photodiode-based receiver.
- **Vibration detection:** Uses a piezoelectric disc to detect physical disturbances or tampering.

The two controllers communicate through a digital signal line. When either sensor detects an intrusion event, the primary controller activates a passive buzzer for five seconds.

## System Architecture

### ESP1 — IR Sensing and Alert Controller
- Drives the IR transmitter.
- Reads the IR receiver through the analog input.
- Receives the piezo detection signal from ESP2.
- Evaluates both detection inputs.
- Activates the buzzer when an intrusion event is detected.

### ESP2 — Vibration Sensing Controller
- Reads the piezoelectric sensor through the analog input.
- Compares the sensor reading against a threshold.
- Sends a digital HIGH signal to ESP1 when vibration is detected.

Communication between the controllers uses a direct digital signal connection rather than a wireless protocol.

## Hardware Components

- 2 × ESP8266 NodeMCU
- IR LED
- 2-pin IR receiver / photodiode
- Piezoelectric disc
- Passive buzzer
- BC547 NPN transistor
- 220 Ω, 1 kΩ and 10 kΩ resistors
- Breadboard and jumper wires

## Firmware

The project contains two independent Arduino sketches:

| File | Function |
|---|---|
| `ESP1_IR_Alarm.ino` | IR sensing, piezo trigger reception and buzzer control |
| `ESP2_Piezo_Sensor.ino` | Piezoelectric vibration sensing and digital signal transmission |

## Detection and Alert Logic

1. ESP1 continuously monitors the IR receiver.
2. ESP2 continuously monitors the piezoelectric sensor.
3. An interrupted IR beam or detected vibration triggers the alert.
4. ESP1 activates the buzzer at 2 kHz for five seconds.
5. The system continues monitoring for subsequent events.

## Documentation

- `Documentation/Circuit_Schematic.png` — Hardware circuit schematic.
- `Documentation/System_Flowchart.png` — System operation flowchart.

## Development Environment

- Arduino IDE
- ESP8266 NodeMCU
- Embedded C/C++

## Notes

The firmware listings are preserved from the original project documentation. The piezo threshold differs between the ESP2 code listing and the report's results section; the code listing specifies 5 ADC units, while the results section reports a calibrated value of 10.

The project was implemented and tested on physical hardware. No simulation was performed.
