#ifndef FRAMEWORK_H
#define FRAMEWORK_H

#include "peripheral.h"

// Underlying initialization function
void initFramework(Peripheral* devList, int count, const char* wifiSSID, const char* wifiPassword);

// Template helper function that automatically infers the array size at compile-time
template <size_t N>
inline void initFramework(Peripheral (&devList)[N], const char* wifiSSID, const char* wifiPassword) {
  initFramework(devList, N, wifiSSID, wifiPassword);
}

// Services client queries and Wi-Fi reconnection cycles
void runFrameworkLoop();

#endif // FRAMEWORK_H
