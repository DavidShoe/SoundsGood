#pragma once
#include <Arduino.h>

#define PIN_B0   ( 8)
#define PIN_B1   ( 9)
#define PIN_B2   (10)
#define PIN_B3   (11)
#define PIN_B4   (12)
#define PIN_B5   (13)

#define PIN_D0   ( 0)
#define PIN_D1   ( 1)
#define PIN_D2   ( 2)
#define PIN_D3   ( 3)
#define PIN_D4   ( 4)
#define PIN_D5   ( 5)
#define PIN_D6   ( 6)
#define PIN_D7   ( 7)


#define SG_SD0_PIN   PIN_B0
#define SG_SD1_PIN   PIN_B1
#define SG_SD2_PIN   PIN_B2
#define SG_SD3_PIN   PIN_B3

#define SG_SIRQ_PIN  PIN_D4
#define SG_STAT0_PIN PIN_D5
#define SG_STAT1_PIN PIN_D6
#define SG_RESET_PIN PIN_D7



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