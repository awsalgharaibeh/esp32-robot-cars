#include <esp_now.h>
#include <WiFi.h>

#define BUTTON_PIN 13  // البن الموصل عليه الزر

typedef struct struct_message {
  int command;  // 0: stop, 1: forward مثلا
} struct_message;

struct_message myData;

uint8_t broadcastAddress[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};  // broadcast; put your car's MAC here to pair

void setup() {
  Serial.begin(115200);

  pinMode(BUTTON_PIN, INPUT_PULLUP); // تفعيل مقاومة السحب الداخلية

  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    while (true);
  }

  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
    while (true);
  }
}

void loop() {
  int buttonState = digitalRead(BUTTON_PIN);

  if (buttonState == LOW) {  // الزر مضغوط
    myData.command = 1;      // أمر للسير للأمام
  } else {
    myData.command = 0;      // أمر إيقاف
  }

  esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *)&myData, sizeof(myData));

  if (result == ESP_OK) {
    Serial.println("Sent successfully");
  } else {
    Serial.println("Error sending the data");
  }

  delay(200); // تأخير للتقليل من إرسال الرسائل بسرعة عالية
}
