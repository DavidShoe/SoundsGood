#include "SoundsGood.hpp"

#define DELAY_TIME 100
#define TIMEOUT_MS 10

void SoundsGood::begin() {
    Serial.println("[SG] begin(): Initializing pins");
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
    digitalWrite(SG_SIRQ_PIN, LOW);

    // Signals from the sound board to the main board
    pinMode(SG_STAT0_PIN, INPUT);     // PB4
#ifdef SG_STAT1_PIN
    pinMode(SG_STAT1_PIN, INPUT);     // optional, may be NC
#endif
    Serial.println("[SG] begin(): Pins initialized");
}

void SoundsGood::reset() {
    Serial.println("[SG] reset(): Asserting RESET low");
    digitalWrite(SG_RESET_PIN, LOW);
    delay(10);
    Serial.println("[SG] reset(): Releasing RESET high");
    digitalWrite(SG_RESET_PIN, HIGH);
    delay(50);
    Serial.println("[SG] reset(): Complete");
}

void SoundsGood::writeNibble(uint8_t nibble, bool sIRQHigh) {
    Serial.print("[SG] writeNibble(): nibble=0x");
    Serial.print(nibble, HEX);
    Serial.print(", SIRQ=");
    Serial.println(sIRQHigh ? "HIGH" : "LOW");
    digitalWrite(SG_SD0_PIN, (nibble >> 0) & 0x01);
    digitalWrite(SG_SD1_PIN, (nibble >> 1) & 0x01);
    digitalWrite(SG_SD2_PIN, (nibble >> 2) & 0x01);
    digitalWrite(SG_SD3_PIN, (nibble >> 3) & 0x01);

    digitalWrite(SG_SIRQ_PIN, sIRQHigh ? HIGH : LOW);
    delayMicroseconds(8); // Increased for reliability
}

void SoundsGood::sendCommand(uint8_t cmd) {
    Serial.print("[SG] sendCommand(): cmd=0x");
    Serial.println(cmd, HEX);
    uint8_t nib = (cmd >> 4) & 0x0F;
    sendHostCode(nib);
}
void SoundsGood::sendHostCode(uint8_t host) {
    host &= 0x0F;
    Serial.print("[SG] sendHostCode(): host nibble=0x");
    Serial.println(host, HEX);

    sendNibble(0x01);
    sendNibble(host);
    sendNibble(0x02);

    bool initial = digitalRead(SG_STAT0_PIN);
    unsigned long timeout = millis() + TIMEOUT_MS;
    Serial.print("[SG] sendHostCode(): Waiting for STAT0 toggle (initial=");
    Serial.print(initial);
    Serial.println(")");
    while (digitalRead(SG_STAT0_PIN) == initial) {
        if (millis() > timeout) {
            Serial.println("[SG] sendHostCode(): WARNING: STAT0 handshake timeout!");
            break;
        }
    }
    Serial.println("[SG] sendHostCode(): STAT0 toggled or timeout");
}

void SoundsGood::sendNibble(uint8_t nib) {
    Serial.print("[SG] sendNibble(): nib=0x");
    Serial.println(nib, HEX);
    digitalWrite(SG_SIRQ_PIN, LOW);
    delayMicroseconds(8); // Increased for reliability

    writeNibble(nib, true);   // rising edge
    writeNibble(nib, false);  // drop SIRQ
}