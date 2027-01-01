#include <esp_now.h>
#include <WiFi.h>

#define ENA 14  // Motor A speed (PWM) pin
#define ENB 32  // Motor B speed (PWM) pin
#define IN1 27  // Motor A direction pin 1
#define IN2 26  // Motor A direction pin 2
#define IN3 25  // Motor B direction pin 1
#define IN4 33  // Motor B direction pin 2

const int speed = 200;  // سرعة السيارة

typedef struct struct_message {
  uint8_t command;  // الأمر المستلم
} struct_message;

struct_message incomingData;

const int freq = 5000;
const int pwmChannelA = 0;
const int pwmChannelB = 1;
const int resolution = 8;

void setMotor(int pwmPin, int dirPin1, int dirPin2, int motorSpeed);

void onReceive(const uint8_t * mac, const uint8_t *incomingDataRaw, int len) {
  memcpy(&incomingData, incomingDataRaw, sizeof(incomingData));
  Serial.printf("Received command: %d\n", incomingData.command);

  if (incomingData.command == 1) {
    carForward();
  } else {
    carStop();
  }
}

void carForward() {
  setMotor(ENA, IN1, IN2, speed);
  setMotor(ENB, IN3, IN4, speed);
}

void carStop() {
  setMotor(ENA, IN1, IN2, 0);
  setMotor(ENB, IN3, IN4, 0);
}

void setMotor(int pwmPin, int dirPin1, int dirPin2, int motorSpeed) {
  int channel = (pwmPin == ENA) ? pwmChannelA : pwmChannelB;

  if (motorSpeed > 0) {
    digitalWrite(dirPin1, HIGH);
    digitalWrite(dirPin2, LOW);
    ledcWrite(channel, motorSpeed);
  } else if (motorSpeed < 0) {
    digitalWrite(dirPin1, LOW);
    digitalWrite(dirPin2, HIGH);
    ledcWrite(channel, -motorSpeed);
  } else {
    digitalWrite(dirPin1, LOW);
    digitalWrite(dirPin2, LOW);
    ledcWrite(channel, 0);
  }
}

void setup() {
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init failed");
    while(1);
  }
  esp_now_register_recv_cb(onReceive);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);

  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  ledcSetup(pwmChannelA, freq, resolution);
  ledcAttachPin(ENA, pwmChannelA);

  ledcSetup(pwmChannelB, freq, resolution);
  ledcAttachPin(ENB, pwmChannelB);

  Serial.println("Ready to receive command");
}

void loop() {
  // لا حاجة لشيء هنا، كل شيء يتم عبر ESP-NOW callback
}
