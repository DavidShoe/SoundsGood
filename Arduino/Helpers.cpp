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

    #ifdef SERIAL_DEBUG
    Serial.print("[ACTION] Sending command 0x");
    Serial.println(cmd, HEX);
    #endif

    if (isLoop) {
        #ifdef SERIAL_DEBUG
        Serial.println("[INFO] Looping sound detected (engine/helicopter).");
        #endif
    }

    sg.sendCommand(cmd);

    if (csvLogging) {
        #ifdef SERIAL_DEBUG
        Serial.print("CMD,0x");
        Serial.print(cmd, HEX);
        Serial.print(",HOST,0x");
        Serial.print(host, HEX);
        Serial.print(",LOOP,");
        Serial.println(isLoop ? "1" : "0");
        #endif
    }

    #ifdef SERIAL_DEBUG
    Serial.println("[DONE]");
    Serial.println();
    #endif
}


#ifdef UNIT_TEST_MODE

struct TestPin {
    const char* name;
    uint8_t pin;
};

TestPin testPins[] = {
    { "RESET", SG_RESET_PIN },
    { "STAT0", SG_STAT0_PIN },
    { "IRQ",   SG_SIRQ_PIN },
    { "SD0",   SG_SD0_PIN },
    { "SD1",   SG_SD1_PIN },
    { "SD2",   SG_SD2_PIN },
    { "SD3",   SG_SD3_PIN },
    // Add more as needed
};

const uint8_t NUM_TEST_PINS = sizeof(testPins) / sizeof(TestPin);

void UnitTestMode() {
    #ifdef SERIAL_DEBUG
    Serial.println("[UNIT] Entering unit test mode.");
    Serial.println("[UNIT] Press < or > to change pins, D to exit.");
    Serial.println();
    #endif

    uint8_t index = 0;
    bool level = false;
    unsigned long lastToggle = millis();

    // Configure all pins as outputs
    for (uint8_t i = 0; i < NUM_TEST_PINS; i++) {
        pinMode(testPins[i].pin, OUTPUT);
        digitalWrite(testPins[i].pin, LOW);
    }

    while (true) {

        // Toggle every 250ms
        if (millis() - lastToggle >= 250) {
            lastToggle = millis();
            level = !level;
            digitalWrite(testPins[index].pin, level ? HIGH : LOW);

            #ifdef SERIAL_DEBUG
            Serial.print("[UNIT] ");
            Serial.print(testPins[index].name);
            Serial.print(" = ");
            Serial.print(level ? "HIGH" : "LOW");
            Serial.println("   [D]one");
            #endif
        }

        // Check for user input
        if (Serial.available()) {
            char c = Serial.read();

            if (c == 'D' || c == 'd') {
                #ifdef SERIAL_DEBUG
                Serial.println("[UNIT] Exiting unit test mode.");
                Serial.println();
                #endif
                return;
            }

            if (c == '>') {
                index = (index + 1) % NUM_TEST_PINS;
                #ifdef SERIAL_DEBUG
                Serial.print("[UNIT] Switched to pin: ");
                Serial.println(testPins[index].name);
                #endif
            }

            if (c == '<') {
                index = (index == 0) ? NUM_TEST_PINS - 1 : index - 1;
                #ifdef SERIAL_DEBUG
                Serial.print("[UNIT] Switched to pin: ");
                Serial.println(testPins[index].name);
                #endif
            }

            // Clear buffer
            while (Serial.available()) Serial.read();
        }
    }
}

#endif