#ifndef API_HANDLERS_H
#define API_HANDLERS_H

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

extern WebServer server;

// Configures REST API route callbacks and starts the HTTP server
void setupWebServer();

void handleRoot();
void handleConfig();
void handleStatus();
void handleControl();
void handleNotFound();

#endif // API_HANDLERS_H
