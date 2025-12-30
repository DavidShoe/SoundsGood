#include "soundsgood.hpp"

void SoundsGood::begin() {
    pinMode(SG_SD0_PIN, OUTPUT);
    pinMode(SG_SD1_PIN, OUTPUT);
    pinMode(SG_SD2_PIN, OUTPUT);
    pinMode(SG_SD3_PIN, OUTPUT);

    pinMode(SG_RESET_PIN, OUTPUT);
    digitalWrite(SG_RESET_PIN, HIGH);
}

void SoundsGood::reset() {
    digitalWrite(SG_RESET_PIN, LOW);
    delay(400);
    digitalWrite(SG_RESET_PIN, HIGH);
    delay(100);
}

void SoundsGood::setDataLines(uint8_t value) {
    digitalWrite(SG_SD0_PIN, value & 0x01);
    digitalWrite(SG_SD1_PIN, value & 0x02);
    digitalWrite(SG_SD2_PIN, value & 0x04);
    digitalWrite(SG_SD3_PIN, value & 0x08);
}

void SoundsGood::writeNibble(uint8_t value) {
    setDataLines(value & 0x0F);
    delayMicroseconds(20);
}

void SoundsGood::sendCommand(uint8_t cmd) {
    uint8_t nib = (cmd >> 4) & 0x0F;
    sendHostCode(nib);
}

void SoundsGood::sendHostCode(uint8_t host) {
    host &= 0x0F;

    // WRITE #1: start frame
    writeNibble(0x01);
    delayMicroseconds(50);

    // WRITE #2: data nibble + flags
    uint8_t v2 = host | 0x01 | 0x20;
    writeNibble(v2);
    delayMicroseconds(50);

    // WRITE #3: strobe (bit 0 low)
    uint8_t v3 = (host | 0x20) & 0xFE;
    writeNibble(v3);
    delayMicroseconds(50);
}

/*

#include "soundsgood.hpp"

void SoundsGood::begin() {
    pinMode(SG_SD0_PIN, OUTPUT);
    pinMode(SG_SD1_PIN, OUTPUT);
    pinMode(SG_SD2_PIN, OUTPUT);
    pinMode(SG_SD3_PIN, OUTPUT);

    pinMode(SG_RESET_PIN, OUTPUT);
    digitalWrite(SG_RESET_PIN, HIGH);

    pinMode(SG_STAT0_PIN, INPUT_PULLUP);
    pinMode(SG_SIRQ_PIN, INPUT_PULLUP);
}

void SoundsGood::reset() {
    digitalWrite(SG_RESET_PIN, LOW);
    delay(10);
    digitalWrite(SG_RESET_PIN, HIGH);
    delay(100);
}

void SoundsGood::setDataLines(uint8_t value) {
    digitalWrite(SG_SD0_PIN, value & 0x01);
    digitalWrite(SG_SD1_PIN, value & 0x02);
    digitalWrite(SG_SD2_PIN, value & 0x04);
    digitalWrite(SG_SD3_PIN, value & 0x08);
}

void SoundsGood::writeNibble(uint8_t value) {
    setDataLines(value & 0x0F);
    delayMicroseconds(20);
}

void SoundsGood::sendCommand(uint8_t cmd) {
    // -----------------------------
    // WRITE #1: Start frame marker
    // -----------------------------
    uint8_t v1 = 0x01;
    writeNibble(v1);
    delayMicroseconds(50);

    // -----------------------------
    // Extract upper nibble (Z80 logic)
    // -----------------------------
    uint8_t nib = (cmd >> 4) & 0x0F;

    // -----------------------------
    // WRITE #2: Data nibble + flags
    // -----------------------------
    uint8_t v2 = nib | 0x01 | 0x20;
    writeNibble(v2);
    delayMicroseconds(50);

    // -----------------------------
    // WRITE #3: Clear bit 0 (strobe)
    // -----------------------------
    uint8_t v3 = (nib | 0x20) & 0xFE;
    writeNibble(v3);
    delayMicroseconds(50);
}
*/