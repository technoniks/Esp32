#include <Arduino.h>
#include <WiFi.h>
#include "wifi_setup.h"

void setupWiFi(const char* ssid, const char* password) {
  // Configure Wi-Fi in dual mode (SoftAP + Station)
  WiFi.mode(WIFI_AP_STA);

  // Starts AP broadcast: ESP32-LED-Control
  bool apResult = WiFi.softAP("ESP32-LED-Control", "12345678");
  if (apResult) {
    Serial.println("Access Point Started!");
    Serial.print("AP IP Address: ");
    Serial.println(WiFi.softAPIP());
  } else {
    Serial.println("AP Mode Failed to start.");
  }

  // Connects to local router
  Serial.print("Connecting to Wi-Fi STA SSID: ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
}
