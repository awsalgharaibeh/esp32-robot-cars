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
3. ESP-NOW: the remote broadcasts by default; set `broadcastAddress` to your car's MAC address to pair them.

## Parts
| Part | Blynk car | ESP-NOW car |
|---|---|---|
| ESP32 development board | 1 | 2 |
| Dual H-bridge motor driver | 1 | 1 |
| DC gear motors | 2 | 2 |
| Push button | | 1 |

## How the ESP-NOW pair works
```mermaid
sequenceDiagram
  participant R as Remote ESP32
  participant C as Car ESP32
  loop every 200 ms
    R->>C: command (1 = button pressed, 0 = released)
    C->>C: drive forward or stop
  end
```

## Ideas to extend
- Add more buttons or a joystick for turning
- Stop the car if no message arrives for half a second

---

**Aws Gharaibeh** · Mechatronics engineering student · [All my projects](https://github.com/awsalgharaibeh) · [LinkedIn](https://www.linkedin.com/in/aws-gharaibeh-ba1755332/) · [Email](mailto:awsalgharaibeh@gmail.com)
