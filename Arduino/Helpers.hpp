#pragma once
#include <Arduino.h>

char AbortableDelay(unsigned long ms);


uint8_t readHexByteFromSerial();

void sendWithDebug(uint8_t cmd);

void UnitTestMode();