#include <Arduino.h>
#include "soundsgood.hpp"
#include "Helpers.hpp"

SoundsGood sg;
unsigned long startTime = 0; // Variable to store start time
const unsigned long interval = 1000; // 1 second

bool csvLogging = false;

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

void setup() {
    Serial.begin(115200);
    sg.begin();
    sg.reset();

   pinMode(LED_BUILTIN, OUTPUT);
    // Blink the built-in LED 3 times to indicate setup is complete
    for (int i = 0; i < 3; i++) {
        digitalWrite(LED_BUILTIN, HIGH);
        delay(200);
        digitalWrite(LED_BUILTIN, LOW);
        delay(200);
    }
    
    Serial.println();
    Serial.println("====================================");
    Serial.println("   Sounds Good Control Console v 0.5 ");
    Serial.println("====================================");
    Serial.println("Commands:");
    Serial.println("  S  - Send silence (00)");
    Serial.println("  R  - Reset sound board (0.5s)");
    Serial.println("  T  - Test sweep (01-FF)");
    Serial.println("  M  - Manual command entry (00-FF)");
    Serial.println("  L  - Toggle CSV logging on/off");
    Serial.println();

    startTime = millis(); // Initialize start time}
}

void loop() {
    // Flash the led every second to show we're alive
    unsigned long elapsedTime = millis() - startTime;
    if (elapsedTime >= interval) {
        digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
        startTime = millis();
    }

    if (!Serial.available())
        return;

    char c = Serial.read();

    // ---------------------------------------------------------
    // S — Silence
    // ---------------------------------------------------------
    if (c == 'S' || c == 's') {
        Serial.println("[ACTION] Sending SILENCE (00)...");
        sendWithDebug(0x00);
        return;
    }

    // ---------------------------------------------------------
    // R — Reset
    // ---------------------------------------------------------
    if (c == 'R' || c == 'r') {
        Serial.println("[ACTION] Resetting sound board (0.5s)...");
        sg.reset();
        Serial.println("[DONE] Reset complete.");
        Serial.println();
        return;
    }

    // ---------------------------------------------------------
    // T — Test sweep
    // ---------------------------------------------------------
    if (c == 'T' || c == 't') {
        Serial.println("[ACTION] Starting test sweep (01-FF)...");
        for (uint16_t v = 1; v <= 255; v++) {
            // Abort test mode if any key is pressed
            if (Serial.available()) {
                Serial.println("[ABORT] Input detected. Exiting test sweep early.");
                // Clear the input buffer
                while (Serial.available()) Serial.read();
                break;
            }

            Serial.print("[TEST] Sending command: 0x");
            Serial.println(v, HEX);

            sendWithDebug((uint8_t)v);

            Serial.println("[WAIT] 1 second...");
            AbortableDelay(1000);

            Serial.println("[ACTION] Sending SILENCE...");
            sendWithDebug(0x00);

            Serial.println("[STEP DONE]");
            Serial.println();
        }

        Serial.println("[DONE] Test sweep complete.");
        Serial.println();
        return;
    }

    // ---------------------------------------------------------
    // M — Manual entry
    // ---------------------------------------------------------
    if (c == 'M' || c == 'm') {
        Serial.println("[INPUT] Enter 2 hex digits (00–FF):");
        uint8_t val = readHexByteFromSerial();

        Serial.print("[ACTION] Sending manual command: 0x");
        Serial.println(val, HEX);

        sendWithDebug(val);
        return;
    }

    // ---------------------------------------------------------
    // L — Toggle CSV logging
    // ---------------------------------------------------------
    if (c == 'L' || c == 'l') {
        csvLogging = !csvLogging;
        Serial.print("[INFO] CSV logging is now ");
        Serial.println(csvLogging ? "ON" : "OFF");
        Serial.println();
        return;
    }

    // ---------------------------------------------------------
    // Ignore anything else
    // ---------------------------------------------------------
}