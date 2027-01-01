# ESP32 Robot Cars

Two ways of driving a two-motor car with an ESP32.

| Folder | What it does |
|---|---|
| `blynk-car/` | Drives the car over Wi-Fi from the Blynk app (V1 forward, V2 backward, V3 left, V4 right) |
| `espnow-remote/` | Push-button transmitter on GPIO 13, sends commands over ESP-NOW |
| `espnow-car/` | Receiver: moves forward while the button is pressed, otherwise stops |

## Setup
- Blynk car: put your own token, Wi-Fi name and password in the sketch.
- ESP-NOW: set `broadcastAddress` in the remote to your car's MAC address.
- The sketches use `ledcSetup` / `ledcAttachPin`, so use Arduino-ESP32 core 2.x.
