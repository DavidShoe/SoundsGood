#include <Arduino.h>
#include "soundsgood.hpp"
#include "Helpers.hpp"

unsigned long startTime = 0;         // Variable to store start time
const unsigned long interval = 1000; // 1 second
uint16_t LoopFlags = 0;
uint16_t SoundExist = 0;
bool csvLogging = false;
SoundsGood sg;

void setup()
{
    Serial.begin(115200);
    sg.begin();
    sg.reset();

    pinMode(LED_BUILTIN, OUTPUT);
    // Blink the built-in LED 3 times to indicate setup is complete
    for (int i = 0; i < 3; i++)
    {
        digitalWrite(LED_BUILTIN, HIGH);
        delay(200);
        digitalWrite(LED_BUILTIN, LOW);
        delay(200);
    }

    Serial.println();
    Serial.println("====================================");
    Serial.println("   Sounds Good Control Console v 0.7 ");
    Serial.println("====================================");
    Serial.println("Commands:");
    Serial.println("  S  - Send silence (00)");
    Serial.println("  R  - Reset sound board (0.5s)");
    Serial.println("  T  - Test sweep (01-FF)");
    Serial.println("  M  - Manual command entry (00-FF)");
    Serial.println("  L  - Toggle CSV logging on/off");
    Serial.println("  U  - Unit test mode (pin toggle)");
    Serial.println();

    startTime = millis(); // Initialize start time
}

void loop()
{
    // Flash the led every second to show we're alive
    unsigned long elapsedTime = millis() - startTime;
    if (elapsedTime >= interval)
    {
        digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
        startTime = millis();
    }

    if (!Serial.available())
        return;

    char c = Serial.read();

    // ---------------------------------------------------------
    // S — Silence
    // ---------------------------------------------------------
    if (c == 'S' || c == 's')
    {
        Serial.println("[ACTION] Sending SILENCE (00)...");
        sendWithDebug(0x00);
        return;
    }

    // ---------------------------------------------------------
    // R — Reset
    // ---------------------------------------------------------
    if (c == 'R' || c == 'r')
    {
        Serial.println("[ACTION] Resetting sound board (0.5s)...");
        sg.reset();
        Serial.println("[DONE] Reset complete.");
        Serial.println();
        return;
    }

    // ---------------------------------------------------------
    // T — Test sweep
    // ---------------------------------------------------------
    if (c == 'T' || c == 't')
    {
        Serial.println("[ACTION] Starting test sweep (01-FF)...");
        for (uint16_t v = 1; v <= 255; v++)
        {
            // Abort immediately if key pressed
            if (Serial.available()) {
                char c = Serial.read();
                if (c == 'X' || c == 'x') {
                    Serial.println("[ABORT] Exiting sweep.");
                    return;
                }
            }

            uint8_t host = (v >> 4) & 0x0F;
            uint16_t mask = (1 << host);

            sendWithDebug((uint8_t)v);

            Serial.println("[WAIT] 1 second...");
            char action = AbortableDelay(1000);

            if (action == 'X' || action == 'x') {
                Serial.println("[ABORT] Exiting sweep.");
                return;
            }

            if (action == 'L' || action == 'l')
            {
                LoopFlags |= mask;
                SoundExist |= mask; // looping implies sound exists
                Serial.println("[TAG] Marked as LOOPING.");
            }

            if (action == 'S' || action == 's')
            {
                SoundExist |= mask;
                Serial.println("[TAG] Marked as SOUND EXISTS.");
            }

            Serial.println("[ACTION] Sending SILENCE...");
            sendWithDebug(0x00);

            Serial.println("[STEP DONE]");
            Serial.println();
        }
        Serial.println("[DONE] Test sweep complete.");
        Serial.println();

        Serial.println("====================================");
        Serial.println("           SWEEP SUMMARY            ");
        Serial.println("====================================");

        for (uint8_t host = 0; host < 16; host++)
        {
            uint16_t mask = (1 << host);

            if (SoundExist & mask)
            {
                Serial.print("Host 0x");
                Serial.print(host, HEX);
                Serial.print("  → Sound played");

                if (LoopFlags & mask)
                {
                    Serial.print(" (looping)");
                }

                Serial.println();
            }
        }

        Serial.println("====================================");
        Serial.println();
        return;
    }

    // ---------------------------------------------------------
    // M — Manual entry
    // ---------------------------------------------------------
    if (c == 'M' || c == 'm')
    {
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
    if (c == 'L' || c == 'l')
    {
        csvLogging = !csvLogging;
        Serial.print("[INFO] CSV logging is now ");
        Serial.println(csvLogging ? "ON" : "OFF");
        Serial.println();
        return;
    }

    // ---------------------------------------------------------
    // U — Unit Test Mode
    // ---------------------------------------------------------
    if (c == 'U' || c == 'u') {
        UnitTestMode();
        return;
    }

    // ---------------------------------------------------------
    // Ignore anything else
    // ---------------------------------------------------------
}