#ifndef WIFI_SETUP_H
#define WIFI_SETUP_H

#include <Arduino.h>

// Configures AP (SoftAP) and connects to local Wi-Fi router (Station)
void setupWiFi(const char* ssid, const char* password);

#endif // WIFI_SETUP_H
