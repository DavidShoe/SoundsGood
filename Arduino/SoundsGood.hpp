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

// Mega2560 Pin Definitions
#define PIN_PA0  (22)
#define PIN_PA1  (23)
#define PIN_PA2  (24)
#define PIN_PA3  (25)
#define PIN_PA4  (26)
#define PIN_PA5  (27)
#define PIN_PA6  (28)
#define PIN_PA7  (29)

#define PIN_PC7  (30)
#define PIN_PC6  (31)
#define PIN_PC5  (32)
#define PIN_PC4  (33)
#define PIN_PC3  (34)
#define PIN_PC2  (35)
#define PIN_PC1  (36)   
#define PIN_PC0  (37)


#define SG_SD0_PIN   PIN_PA0
#define SG_SD1_PIN   PIN_PA2
#define SG_SD2_PIN   PIN_PA4
#define SG_SD3_PIN   PIN_PA6

#define SG_SIRQ_PIN  PIN_PC7
#define SG_STAT0_PIN PIN_PC5
#define SG_STAT1_PIN PIN_PC3
#define SG_RESET_PIN PIN_PC1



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