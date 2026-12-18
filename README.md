# WSN

Course: Wireless Sensor Networks, Universidad Politécnica de Madrid (UPM), ETSII, 2026/27.
Authors: `<Meriam Guidara>`, `<Auguste Verrier>`

## Table of contents
 
1. [Project overview](#1-project-overview)
2. [System architecture](#2-system-architecture)
3. [Hardware](#3-hardware)
4. [Repository structure](#4-repository-structure)
5. [Quick start](#5-quick-start)
6. [Node firmware](#6-node-firmware)
7. [Communication and MQTT contract](#7-communication-and-mqtt-contract)
8. [Decision logic](#8-decision-logic)
9. [Gateway](#9-gateway)
10. [Security](#10-security)
11. [Power and energy](#11-power-and-energy)
12. [Testing and evaluation](#12-testing-and-evaluation)
13. [Results](#13-results)
14. [Project status](#14-project-status)
15. [Known limitations](#15-known-limitations)

 
---
 
## 1. Project overview
 
### Goal
 
Detect an intrusion in a home using a wireless sensor network, with few false alarms and a long battery life.
 
### Key idea
 
- Each node **measures a continuous distance** (mm) to the nearest object in its field of view.
- The node **filters locally** (median filter, baseline, hysteresis, small state machine) and publishes only **events** and a slow **heartbeat**, not every sample.
- The **gateway decides globally**: it combines events from several nodes, the system mode (disarmed / armed_home / armed_away), the time of day and recent history into a **threat score**. When the score passes a threshold, the alarm is raised.
- Principle: **filter locally, decide globally.**
 
The final output is binary (alarm yes/no), but the path to it has several stages, each removing one kind of error:
 
```
raw distance -> filter -> features -> node state machine -> gateway fusion -> context rules -> ALARM yes/no
```

 
### Features
 
- Continuous distance sensing with median filtering and baseline calibration
- Node state machine `IDLE -> CANDIDATE -> CONFIRMED -> LINGERING` with `enter` / `exit` events
- MQTT over 6LoWPAN/RPL through a border router (SLIP tunnel to the host)
- Remote configuration by MQTT commands (`interval=N`, `read`, `siren=on`, ...)
- Gateway with modes, entry/exit delay, decaying threat score, sequence (path) detection, node-lost detection
- Alerts by Telegram, siren actuator node, CSV/SQLite logging
- Security: broker authentication, topic ACLs, replay detection, tamper detection
- Measurement tools and an evaluation comparing a simple threshold with the full logic
 
---

<img width="1462" height="637" alt="image" src="https://github.com/user-attachments/assets/216486cd-58ff-4ed7-b0d3-0e8f5d834049" />   

### Life of one alarm
 
1. An object enters the sensor field. Several consecutive filtered samples deviate from the baseline.
2. The node state machine moves `IDLE -> CANDIDATE -> CONFIRMED` and sets an event flag.
3. `process_poll()` wakes the MQTT process, which publishes the event with QoS 1.
4. The frame travels over RPL to the border router, then through the SLIP tunnel to Mosquitto.
5. The broker acknowledges (PUBACK) and forwards to the gateway, subscribed to `home/#`.
6. The gateway updates the threat score according to the mode and context.
7. If the score reaches the alarm threshold (and no disarm happens during the entry delay), the gateway publishes `siren=on,60` and sends a Telegram message.
8. The siren node receives the command and activates the buzzer.

 
## 3. Hardware
 
| Item | Qty | Notes |
|---|---|---|
| Cookie node (EFR32MG12, CEI-UPM) | 3 | 1 border router, 1+ distance node, 1 siren node |
| Distance sensor | 1 | **VL53L5CX-SATEL** (Time-of-Flight, I2C) |
| Giroscope | 1 | we need the datasheet of the board |
| Buzzer | 1 | Siren actuator, driven from a GPIO |
| Host | 1 | PC (Ubuntu) or Raspberry Pi running Mosquitto and the gateway |
| USB cables | | Border router to host, flashing, serial console | 

<img width="778" height="920" alt="image" src="https://github.com/user-attachments/assets/9fc4d505-62f8-4670-8a5d-0e4dbc599c23" />

## Debug cases
### Steps for running the interraction between the border router and the mqtt node 
- open a 1st terminal in contiki-ng/tools/serial-io: run `sudo ./tunslip6 -s /dev/ttyUSB0 -B115200 fd00::1/64` then keep it running
- open a 2nd terminal anywhere : `mosquitto_sub -h localhost -t "cookie/sensor"` then wait for the incomming sensor data

--> It might be usefull to check `mosquitto -v` and if it dosen't work do `sudo service mosquitto stop`
--> the border router must be connected to the tty/USB0 (usb - c to computer), the mqtt connected to the other board 
