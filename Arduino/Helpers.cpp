#include "SoundsGood.hpp"
#include "Helpers.hpp"

extern bool csvLogging;


char AbortableDelay(unsigned long ms) {
    unsigned long start = millis();

    while (millis() - start < ms) {
        if (Serial.available()) {
            char c = Serial.read();

            // Clear any extra buffered input
            while (Serial.available()) Serial.read();

            return c;  // return the character pressed
        }
    }

    return 0; // no key pressed
}


uint8_t readHexByteFromSerial() {
    while (!Serial.available()) { }
    char hi = Serial.read();

    while (!Serial.available()) { }
    char lo = Serial.read();

    auto hexToNib = [](char c) -> int {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'A' && c <= 'F') return 10 + (c - 'A');
        if (c >= 'a' && c <= 'f') return 10 + (c - 'a');
        return -1;
    };

    int h = hexToNib(hi);
    int l = hexToNib(lo);

    if (h < 0 || l < 0) return 0;

    return (uint8_t)((h << 4) | l);
}

void sendWithDebug(uint8_t cmd) {
    uint8_t host = (cmd >> 4) & 0x0F;
    bool isLoop = (host == 0x1);

    Serial.print("[ACTION] Sending command 0x");
    Serial.println(cmd, HEX);

    if (isLoop) {
        Serial.println("[INFO] Looping sound detected (engine/helicopter).");
    }

    sg.sendCommand(cmd);

    if (csvLogging) {
        Serial.print("CMD,0x");
        Serial.print(cmd, HEX);
        Serial.print(",HOST,0x");
        Serial.print(host, HEX);
        Serial.print(",LOOP,");
        Serial.println(isLoop ? "1" : "0");
    }

    Serial.println("[DONE]");
    Serial.println();
}
