#pragma once
#include <Arduino.h>

#define SG_SD0_PIN   2
#define SG_SD1_PIN   3
#define SG_SD2_PIN   4
#define SG_SD3_PIN   5

#define SG_RESET_PIN 8

class SoundsGood {
public:
    void begin();
    void reset();
    void sendHostCode(uint8_t host);   // NEW: send 0–15 directly
    void sendCommand(uint8_t cmd);     // full 8‑bit command (upper nibble used)

private:
    void writeNibble(uint8_t value);
    void setDataLines(uint8_t value);
};