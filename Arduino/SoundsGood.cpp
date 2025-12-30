#include "soundsgood.hpp"

void SoundsGood::begin() {

    // Data lines from main board to sound board
    pinMode(SG_SD0_PIN, OUTPUT);
    pinMode(SG_SD1_PIN, OUTPUT);
    pinMode(SG_SD2_PIN, OUTPUT);
    pinMode(SG_SD3_PIN, OUTPUT);

    // Set data lines low initially
    digitalWrite(SG_SD0_PIN, LOW);
    digitalWrite(SG_SD1_PIN, LOW);
    digitalWrite(SG_SD2_PIN, LOW);
    digitalWrite(SG_SD3_PIN, LOW);

    // Reset line from main board to sound board
    // This is active low
    pinMode(SG_RESET_PIN, OUTPUT);
    digitalWrite(SG_RESET_PIN, HIGH);

    // Signal from main board to sound board
    // This is active low IRQ
    pinMode(SG_SIRQ_PIN, OUTPUT);    // CA1
    digitalWrite(SG_SIRQ_PIN, HIGH);

    // Signals from the sound board to the main board
    pinMode(SG_STAT0_PIN, INPUT);     // PB4
    pinMode(SG_STAT1_PIN, INPUT);     // optional, may be NC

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
