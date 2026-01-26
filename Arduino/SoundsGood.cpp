#include "SoundsGood.hpp"

#define DELAY_TIME 100
#define TIMEOUT_MS 10

#define IRQ_MASK 0x01
#define SD_MASK 0x1E
#define RESET_MASK 0x20

void SoundsGood::begin() {
    #ifdef SERIAL_DEBUG
    Serial.println(F("[SG] begin(): Initializing pins"));
    #endif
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
    #ifdef SERIAL_DEBUG
    Serial.println(F("[SG] begin(): Pins initialized"));
    #endif
}

void SoundsGood::reset() {
    #ifdef SERIAL_DEBUG
    Serial.println(F("[SG] reset(): Asserting RESET low"));
    #endif
    digitalWrite(SG_RESET_PIN, LOW);
    delay(10);
    #ifdef SERIAL_DEBUG
    Serial.println(F("[SG] reset(): Releasing RESET high"));
    #endif
    digitalWrite(SG_RESET_PIN, HIGH);
    delay(50);
    #ifdef SERIAL_DEBUG
    Serial.println(F("[SG] reset(): Complete"));
    #endif
}

void SoundsGood::writeNibble(uint8_t nibble, bool sIRQHigh) {
    #ifdef SERIAL_DEBUG
    Serial.print(F("[SG] writeNibble(): nibble=0x"));
    Serial.print(nibble, HEX);
    Serial.print(F(", SIRQ="));
    Serial.println(sIRQHigh ? F("HIGH") : F("LOW"));
    #endif
    digitalWrite(SG_SD0_PIN, (nibble >> 0) & 0x01);
    digitalWrite(SG_SD1_PIN, (nibble >> 1) & 0x01);
    digitalWrite(SG_SD2_PIN, (nibble >> 2) & 0x01);
    digitalWrite(SG_SD3_PIN, (nibble >> 3) & 0x01);

    digitalWrite(SG_SIRQ_PIN, sIRQHigh ? HIGH : LOW);
    delayMicroseconds(8); // Increased for reliability
}

void SoundsGood::sendCommand(uint8_t cmd) {
    #ifdef SERIAL_DEBUG
    Serial.print(F("[SG] sendCommand(): cmd=0x"));
    Serial.println(cmd, HEX);
    #endif
    uint8_t nib = (cmd >> 4) & 0x0F;
    sendHostCode(nib);
}
void SoundsGood::sendHostCode(uint8_t host) {
    host &= 0x0F;
    #ifdef SERIAL_DEBUG
    Serial.print(F("[SG] sendHostCode(): host nibble=0x"));
    Serial.println(host, HEX);
    #endif

    sendNibble(0x01);
    sendNibble(host);
    sendNibble(0x02);

    // Inspection of z80 source code shows no STAT0 handshake is done
    // this signal was removed for the cheep squeak deluxe board.
//    bool initial = digitalRead(SG_STAT0_PIN);
//     unsigned long timeout = millis() + TIMEOUT_MS;
//     Serial.print("[SG] sendHostCode(): Waiting for STAT0 toggle (initial=");
//     Serial.print(initial);
//     Serial.println(")");
//     while (digitalRead(SG_STAT0_PIN) == initial) {
//         if (millis() > timeout) {
//             Serial.println("[SG] sendHostCode(): WARNING: STAT0 handshake timeout!");
//             break;
//         }
//     }
//     Serial.println("[SG] sendHostCode(): STAT0 toggled or timeout");
}

void SoundsGood::sendNibble(uint8_t nib) {
    #ifdef SERIAL_DEBUG
    Serial.print(F("[SG] sendNibble(): nib=0x"));
    Serial.println(nib, HEX);
    #endif
    digitalWrite(SG_SIRQ_PIN, LOW);
    delayMicroseconds(8); // Increased for reliability

    writeNibble(nib, true);   // rising edge
    writeNibble(nib, false);  // drop SIRQ
}

char buffer[80];
void SoundsGood::SendSoundCommand(uint8_t cmd) {
    sprintf(buffer, "[SG] SendSoundCommand(): cmd=[0x%02X]\n", cmd);
    #ifdef SERIAL_DEBUG
    Serial.println(buffer);
    #endif
    byte LowNibble = cmd & 0x0F;
    byte HighNibble = cmd & 0xF0;

    // Because the data is going on bits DB1–DB4 we need to shift left by 1
    // As reset is active low we always keep it high during normal operation
    byte Command1 = (LowNibble << 1) | RESET_MASK;
    byte Command2 = (LowNibble << 1) | IRQ_MASK | RESET_MASK;

    // Because the data is going on bits DB1–DB4 we need to shift right by 3
    byte Command3 = (HighNibble >> 3) | IRQ_MASK  | RESET_MASK;
    byte Command4 = (HighNibble >> 3) | RESET_MASK;

    OP6(Command1);
    delayMicroseconds(8);
    OP6(Command2);
    delayMicroseconds(8);
    OP6(Command3);
    delayMicroseconds(8);
    OP6(Command4);
    delayMicroseconds(8);
    sprintf(buffer, "[SG] SendSoundCommand(): cmd=[0x%02X] sent.", cmd);
    #ifdef SERIAL_DEBUG
    Serial.println(buffer);
    #endif
// KNown working sequence for sending 0x6A command
    // OP6(0x34);
    // delayMicroseconds(8);
    // OP6(0x35);
    // delayMicroseconds(8);
    // OP6(0x2D);
    // delayMicroseconds(8);
    // OP6(0x2C);
    // delayMicroseconds(8);
}


// Route Z80 OP6 output byte to Arduino pins
void SoundsGood::OP6(uint8_t value) {
    // Get the IRQ value
    byte irq = value & IRQ_MASK;

    // Set the data lines and control lines
    byte data = (value & SD_MASK) >> 1;
    
    // Get the reset value
    byte reset = (value & RESET_MASK) >> 5;
    if (reset == 0) {
        // Active low reset
        #ifdef SERIAL_DEBUG
        Serial.println(F("[SG] OP6(): Asserting RESET low"));
        #endif
        digitalWrite(SG_RESET_PIN, LOW);
    } else {
        digitalWrite(SG_RESET_PIN, HIGH);
    }

    // Set the output data lines, keeping whatever was in the high nibble
    DATA_PORT = data | (DATA_PORT & 0x30);

    // OP60–OP67: DB0–DB7
    // OP60: STI (SIRQ)
    digitalWrite(SG_SIRQ_PIN, (value >> 0) & 0x01);
    // OP61: SD0
    digitalWrite(SG_SD0_PIN, (value >> 1) & 0x01);
    // OP62: SD1
    digitalWrite(SG_SD1_PIN, (value >> 2) & 0x01);
    // OP63: SD2
    digitalWrite(SG_SD2_PIN, (value >> 3) & 0x01);
    // OP64: SD3
    digitalWrite(SG_SD3_PIN, (value >> 4) & 0x01);
    // OP65: RESET (active low)
    digitalWrite(SG_RESET_PIN, (value >> 5) & 0x01 ? HIGH : LOW);
    // OP66, OP67: Not connected
    #ifdef SERIAL_DEBUG
    Serial.print(F("[SG] OP6(): value=0x"));
    Serial.print(value, HEX);
    Serial.print(F(" SIRQ=")); Serial.print((value >> 0) & 0x01, HEX);
    Serial.print(F(" SD0=")); Serial.print((value >> 1) & 0x01, HEX);
    Serial.print(F(" SD1=")); Serial.print((value >> 2) & 0x01, HEX);
    Serial.print(F(" SD2=")); Serial.print((value >> 3) & 0x01, HEX);
    Serial.print(F(" SD3=")); Serial.print((value >> 4) & 0x01, HEX);
    Serial.print(F(" RESET=")); Serial.println((value >> 5) & 0x01 ? F("HIGH") : F("LOW"));
    #endif
}
