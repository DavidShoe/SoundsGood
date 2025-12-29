// SoundsGood.cpp
#include "SoundsGood.hpp"



void SoundsGood::begin() {
    // Set up the 4-bit command bus pins
    pinMode(SG_SD0_PIN, OUTPUT);
    pinMode(SG_SD1_PIN, OUTPUT);
    pinMode(SG_SD2_PIN, OUTPUT);
    pinMode(SG_SD3_PIN, OUTPUT);

    // Optional status lines (if used)
#ifdef SG_STAT0_PIN
    pinMode(SG_STAT0_PIN, INPUT);
#endif
#ifdef SG_SIRQ_PIN
    pinMode(SG_SIRQ_PIN, INPUT);
#endif

    // Reset pin (if used)
#ifdef SG_RESET_PIN
    pinMode(SG_RESET_PIN, OUTPUT);
    digitalWrite(SG_RESET_PIN, HIGH); // Not asserting reset
#endif
}

void SoundsGood::sendRaw(uint8_t cmd, uint8_t unused) {
    // Write 4-bit command to the bus
    digitalWrite(SG_SD0_PIN, (cmd >> 0) & 1);
    digitalWrite(SG_SD1_PIN, (cmd >> 1) & 1);
    digitalWrite(SG_SD2_PIN, (cmd >> 2) & 1);
    digitalWrite(SG_SD3_PIN, (cmd >> 3) & 1);
    strobe();
}

void SoundsGood::sendCommand(uint8_t cmd) {
    // For now, just send the 4-bit command directly
    sendRaw(cmd, 0);
}

void SoundsGood::strobe() {
    // If a strobe pin is needed, implement here. Otherwise, this is a no-op.
    // (No strobe pin defined in macros, so left empty)
}