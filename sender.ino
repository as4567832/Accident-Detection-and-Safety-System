#include <WiFi.h>
#include <esp_now.h>

#define SWITCH_PIN 15
#define MQ_PIN 34

typedef struct {
  bool helmet;
  bool alcohol;
} HelmetData;

HelmetData data;

// Bike ESP32 MAC Address
uint8_t bikeMAC[] = {0x24,0x6F,0x28,0xAA,0xBB,0xCC};

void setup() {
  Serial.begin(115200);

  pinMode(SWITCH_PIN, INPUT_PULLUP);

  WiFi.mode(WIFI_STA);

  if (esp_now_init()!=ESP_OK) {
    return;
  }

  esp_now_peer_info_t peer={};

  memcpy(peer.peer_addr,bikeMAC,6);

  peer.channel=0;

  peer.encrypt=false;

  esp_now_add_peer(&peer);
}

void loop() {

  bool helmetPressed =
      digitalRead(SWITCH_PIN)==LOW;

  int mq =
      analogRead(MQ_PIN);

  bool alcohol =
      mq > 1800;

  data.helmet =
      helmetPressed;

  data.alcohol =
      alcohol;

  esp_now_send(
      bikeMAC,
      (uint8_t*)&data,
      sizeof(data));

  Serial.println(
      helmetPressed &&
      !alcohol ?
      "ALLOW":"BLOCK");

  delay(1000);
}