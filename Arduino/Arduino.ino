#include <Arduino.h>
#include "SoundsGood.hpp"
SoundsGood soundsGood;

#define SG_SD0_PIN      2
#define SG_SD1_PIN      3
#define SG_SD2_PIN      4
#define SG_SD3_PIN      5

#define SG_STAT0_PIN    6
#define SG_SIRQ_PIN     7

#define SG_RESET_PIN    8

void setup() {
    pinMode(LED_BUILTIN, OUTPUT);
    Serial.begin(19200);

    Serial.write("SoundsGood Test Starting v.01...\n");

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