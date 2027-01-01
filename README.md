# 🚗 ESP32 Robot Cars

Two ways to drive a two-motor car with an ESP32: from a phone, or from a second ESP32.

![ESP32](https://img.shields.io/badge/MCU-ESP32-blue) ![Arduino](https://img.shields.io/badge/Arduino--ESP32-core_2.x-teal)

```mermaid
flowchart LR
  P[Blynk app] -- Wi-Fi --> C1[ESP32 car]
  B[Button + ESP32] -- ESP-NOW --> C2[ESP32 car]
```

| Folder | What it does |
|---|---|
| `blynk-car/` | Phone control: V1 forward, V2 backward, V3 left, V4 right |
| `espnow-remote/` | Button on GPIO 13, sends a command every 200 ms |
| `espnow-car/` | Moves forward while the button is pressed, otherwise stops |

## Wiring
| Signal | Blynk car | ESP-NOW car |
|---|---|---|
| ENA / ENB | 32 / 21 | 14 / 32 |
| IN1, IN2 | 26, 25 | 27, 26 |
| IN3, IN4 | 18, 19 | 25, 33 |

## Setup
1. Install Arduino-ESP32 core **2.x** (the sketches use `ledcSetup` / `ledcAttachPin`).
2. Blynk car: install the Blynk library, then set your token, Wi-Fi name and password.
3. ESP-NOW: set `broadcastAddress` in the remote to your car's MAC address.
