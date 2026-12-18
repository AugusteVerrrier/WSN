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
