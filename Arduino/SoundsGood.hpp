#pragma once
#include <Arduino.h>

// -----------------------------
// Pin assignments (fill these in)
// -----------------------------
#define SG_SD0_PIN   2
#define SG_SD1_PIN   3
#define SG_SD2_PIN   4
#define SG_SD3_PIN   5

#define SG_RESET_PIN 8

// Optional inputs
#define SG_STAT0_PIN 6
#define SG_SIRQ_PIN  7

class SoundsGood {
public:
    void begin();
    void reset();
    void sendCommand(uint8_t cmd);

private:
    void writeNibble(uint8_t value);
    void setDataLines(uint8_t value);
};