#include <ArduinoOTA.h>
#include <ESP8266WiFi.h>
#include "ESPAsyncUDP.h"
#include "config.h"

const char * ssid = WIFI_SSID;
const char * password = WIFI_PASSWORD;

AsyncUDP udp;
unsigned long lastBroadcast;

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  if (WiFi.waitForConnectResult() != WL_CONNECTED) {
    Serial.println("WiFi Failed");
    while (1) {
      delay(1000);
    }
  }
  ArduinoOTA.onStart([]() {
    if (ArduinoOTA.getCommand() == U_FLASH) {
      Serial.println("Start updating sketch");
    } else {
      Serial.println("Start updating fs");
    }
  });
  ArduinoOTA.onEnd([]() { Serial.println("\nEnd"); });
  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
    Serial.printf("Progress: %u%%\r", (progress / (total / 100)));
  });
  ArduinoOTA.onError([](ota_error_t error) {
    Serial.printf("Error[%u]: ", error);
    switch (error) {
    case OTA_AUTH_ERROR:
      Serial.println("Auth failed");
      return;
    case OTA_BEGIN_ERROR:
      Serial.println("Begin failed");
      return;
    case OTA_CONNECT_ERROR:
      Serial.println("Connect failed");
      return;
    case OTA_RECEIVE_ERROR:
      Serial.println("Receive failed");
      return;
    case OTA_END_ERROR:
      Serial.println("End failed");
      return;
    }
  });
  ArduinoOTA.begin();
  lastBroadcast = 0;
  lastBroadcast -= 30000;
}

void loop() {
  ArduinoOTA.handle();
  unsigned long now = millis();
  if (now - lastBroadcast > 30000) {
    // Send broadcast on port 1234
    lastBroadcast = now;
    udp.broadcastTo("HTCPCP/1.0 418 I'm not a coffee pot\x0D\x0A"
                    "Content-Length: 0\x0D\x0A"
                    "\x0D\x0A",
                    5678);
  }
}
