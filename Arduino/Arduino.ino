#include <Arduino.h>
#include "soundsgood.hpp"

SoundsGood sg;

unsigned long startTime = 0; // Variable to store start time
const unsigned long interval = 10000; // 10 seconds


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
    Serial.println("   Sounds Good Test Console Ready v.04");
    Serial.println("====================================");
    Serial.println("Type 0–F to send a host code");
    Serial.println("Type R to reset the sound board");
    Serial.println();

    startTime = millis(); // Initialize start time
}

void loop() {
    // Flash the led every second to show we're alive
    unsigned long elapsedTime = millis() - startTime;
    if (elapsedTime >= 1000) {
        digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
        startTime = millis();
    }

    if (!Serial.available())
        return;

    char c = Serial.read();

    // Reset command
    if (c == 'R' || c == 'r') {
        Serial.println("[ACTION] Sending RESET to sound board...");
        sg.reset();
        Serial.println("[DONE] Sound board reset complete.");
        Serial.println();
        return;
    }

    // Hex digit?
    uint8_t host;

    if (c >= '0' && c <= '9')
        host = c - '0';
    else if (c >= 'A' && c <= 'F')
        host = 10 + (c - 'A');
    else if (c >= 'a' && c <= 'f')
        host = 10 + (c - 'a');
    else
        return; // ignore anything else

    Serial.print("[ACTION] Sending host code: 0x");
    Serial.println(host, HEX);

    sg.sendHostCode(host);

    Serial.println("[DONE] Command sent.");
    Serial.println();
}

/*
#include <Arduino.h>
#include "SoundsGood.hpp"
SoundsGood soundsGood;

void setup() {
    pinMode(LED_BUILTIN, OUTPUT);
    Serial.begin(19200);

    Serial.write("SoundsGood Test Starting v.02...\n");

    // Blink the built-in LED 3 times to indicate setup is complete
    for (int i = 0; i < 3; i++) {
        digitalWrite(LED_BUILTIN, HIGH);
        delay(200);
        digitalWrite(LED_BUILTIN, LOW);
        delay(200);
    }

    // setup SoundsGood module
    Serial.write("Initializing SoundsGood module...\n");
    soundsGood.begin();

    Serial.write("Resetting SoundsGood module...\n");
    soundsGood.reset();
    delay(500);

    Serial.write("Startup done\n");
}

#define COMMAND_SILENCE 0x00

#define COMMAND_HELICOPTER_STOP 0x01
#define COMMAND_HELICOPTER 0x10


void loop() {
    Serial.write("Sending SoundsGood commands...\n");
    // Example: send command 0x10 (helicopter)
    soundsGood.sendCommand(COMMAND_HELICOPTER);

    // let it play for 2 seconds
    Serial.write("Waiting 2 seconds...\n");
    delay(2000);

    // Example: stop command 0x01 (helicopter stop)
    Serial.write("Stopping helicopter sound...\n");
    soundsGood.sendCommand(COMMAND_HELICOPTER_STOP);

    // 2 seconds of silence
    Serial.write("Waiting 2 seconds of silence...\n");
    delay(2000);
}
*/