// SoundsGood.hpp
#pragma once
#include <Arduino.h>

//
// Sounds Good Board – Arduino Pin Mapping
// (Fill in the Arduino pin numbers you choose)
//

// -----------------------------
// J1 Connector (9‑pin KK156)
// -----------------------------


// Serial Data (4‑bit command bus)
#define SG_SD0_PIN      2   // J1‑4  (PB0)
#define SG_SD1_PIN      3   // J1‑3  (PB1)
#define SG_SD2_PIN      4   // J1‑9  (PB2)
#define SG_SD3_PIN      5   // J1‑8  (PB3)

// Status lines (optional)
#define SG_STAT0_PIN    6   // J1‑6  (PB4)
#define SG_SIRQ_PIN     7   // J1‑2  (CA1)

// Reset (active‑low)
#define SG_RESET_PIN    8   // J2‑9

// Power pins (DO NOT drive from Arduino)
// #define SG_GND_PIN_1    // J2‑1
// #define SG_GND_PIN_2    // J2‑2
// #define SG_GND_PIN_3    // J2‑7
// #define SG_GND_PIN_4    // J2‑11
// J2‑3,4 = +5V (board supply)
// J2‑5,6 = +12V (amp supply)
// J2‑8 = Key
// J2‑10 = Reset (NC)
// J2‑12 = NC

class SoundsGood {
public:
    void begin();
    void sendRaw(uint8_t porta, uint8_t portb);
    void sendCommand(uint8_t cmd);
private:
    void strobe();
};