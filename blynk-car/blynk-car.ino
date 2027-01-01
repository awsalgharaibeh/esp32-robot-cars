#define BLYNK_TEMPLATE_ID ""
#define BLYNK_TEMPLATE_NAME "New Template"
#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_TOKEN"

#define BLYNK_PRINT Serial
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

// WiFi info 
char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";


const int IN1 = 26;
const int IN2 = 25;
const int ENA = 32;

const int IN3 = 18;
const int IN4 = 19;
const int ENB = 21;


const int pwmFreq = 20000;
const int pwmResolution = 8;
const int pwmChannelA = 0;
const int pwmChannelB = 1;

int speedValue = 200; 


void setMotorA(int pwmVal, bool forward) {
  if (pwmVal <= 0) {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
  } else {
    if (forward) {
      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);
    } else {
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, HIGH);
    }
  }
  ledcWrite(pwmChannelA, pwmVal);
}

void setMotorB(int pwmVal, bool forward) {
  if (pwmVal <= 0) {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
  } else {
    if (forward) {
      digitalWrite(IN3, HIGH);
      digitalWrite(IN4, LOW);
    } else {
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, HIGH);
    }
  }
  ledcWrite(pwmChannelB, pwmVal);
}

void stopAll() {
  setMotorA(0, true);
  setMotorB(0, true);
}

void moveForward() {
  setMotorA(speedValue, true);
  setMotorB(speedValue, true);
}

void moveBackward() {
  setMotorA(speedValue, false);
  setMotorB(speedValue, false);
}

void turnLeft() {
  setMotorA(speedValue / 2, true);
  setMotorB(speedValue, true);
}

void turnRight() {
  setMotorA(speedValue, true);
  setMotorB(speedValue / 2, true);
}

BLYNK_WRITE(V1) { if (param.asInt()) moveForward(); else stopAll(); }
BLYNK_WRITE(V2) { if (param.asInt()) moveBackward(); else stopAll(); }
BLYNK_WRITE(V3) { if (param.asInt()) turnLeft(); else stopAll(); }
BLYNK_WRITE(V4) { if (param.asInt()) turnRight(); else stopAll(); }


void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  ledcSetup(pwmChannelA, pwmFreq, pwmResolution);
  ledcAttachPin(ENA, pwmChannelA);
  ledcSetup(pwmChannelB, pwmFreq, pwmResolution);
  ledcAttachPin(ENB, pwmChannelB);

  stopAll();

  Serial.println("Connecting to WiFi & Blynk...");
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}


void loop() {
  Blynk.run();
}
