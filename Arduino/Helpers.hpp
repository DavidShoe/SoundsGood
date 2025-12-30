#pragma once
#include <Arduino.h>

// Returns true if the delay completed normally
// Returns false if aborted by user input
bool AbortableDelay(unsigned long ms);


uint8_t readHexByteFromSerial();

void sendWithDebug(uint8_t cmd);