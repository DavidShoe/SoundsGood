#pragma once
#include <Arduino.h>
#include <pins_arduino.h>


// Uno Pin Definitions
// #define PIN_B0   ( 8)
// #define PIN_B1   ( 9)
// #define PIN_B2   (10)
// #define PIN_B3   (11)
// #define PIN_B4   (12)
// #define PIN_B5   (13)

// #define PIN_D0   ( 0)
// #define PIN_D1   ( 1)
// #define PIN_D2   ( 2)
// #define PIN_D3   ( 3)
// #define PIN_D4   ( 4)
// #define PIN_D5   ( 5)
// #define PIN_D6   ( 6)
// #define PIN_D7   ( 7)


// Mega2560 Port B (PB0–PB7): These are spread between the extension connector and the 
// default arduino digital pins
#define PIN_PB0  (53)
#define PIN_PB1  (52)
#define PIN_PB2  (51)
#define PIN_PB3  (50)
// On the Mega2560, PB4–PB7 are digital pins 10–13
#define PIN_PB4  (10)
#define PIN_PB5  (11)
#define PIN_PB6  (12)
#define PIN_PB7  (13)

// Mega2560 Port L (PL0–PL7): Digital 49–42
#define PIN_PL7  (42)
#define PIN_PL6  (43)
#define PIN_PL5  (44)
#define PIN_PL4  (45)
#define PIN_PL3  (46)
#define PIN_PL2  (47)
#define PIN_PL1  (48)
#define PIN_PL0  (49)


// Data pins
#define SG_SD0_PIN   PIN_PL0
#define SG_SD1_PIN   PIN_PL1
#define SG_SD2_PIN   PIN_PL2
#define SG_SD3_PIN   PIN_PL3
#define DATA_PORT    PORTL

// Control pins
#define SG_SIRQ_PIN  PIN_PB0
#define SG_STAT0_PIN PIN_PB1
#define SG_STAT1_PIN PIN_PB2
#define SG_RESET_PIN PIN_PB3


class SoundsGood {
public:
    void begin();
    void reset();
    void sendHostCode(uint8_t host);  
    void sendCommand(uint8_t cmd);     // full 8‑bit command (upper nibble used)
    void OP6(uint8_t value);           // Route Z80 OP6 output byte to Arduino pins
    void SendSoundCommand(uint8_t cmd);

private:
    void sendNibble(uint8_t nib);
    void writeNibble(uint8_t nibble, bool sIRQHigh);
    void writeNibble(uint8_t value);
    void setDataLines(uint8_t value);
};

extern SoundsGood sg;