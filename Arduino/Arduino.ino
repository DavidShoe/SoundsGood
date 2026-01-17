#include <Arduino.h>

#include <LcdKeypad.h>
#include <LiquidTWI2.h>

#include <SpinTimer.h>
#include <SpinTimerContext.h>
#include <UptimeInfo.h>


#include "soundsgood.hpp"
#include "Helpers.hpp"
#include "LCD_UI.hpp"

unsigned long startTime = 0;         // Variable to store start time
const unsigned long interval = 1000; // 1 second
uint8_t LoopFlags = 0;
uint8_t SoundExist = 0;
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

    lcdUiInit();
    lcdShowMenu(true);

    startTime = millis(); // Initialize start time
}


void loop()
{
    // Flash the led every second to show we're alive
    static bool ledBlinkState = false;
    unsigned long elapsedTime = millis() - startTime;
    if (elapsedTime >= interval)
    {
        ledBlinkState = !ledBlinkState;
        digitalWrite(LED_BUILTIN, ledBlinkState);
        startTime = millis();
        lcdShowMenu(ledBlinkState);
    }

    // Button-based menu navigation
    int btns = lcdReadButtons();
    static int lastBtns = 0;
    extern int menuIndex;
    const int menuCount = 6;
    // Menu: 0-Heli, 1-Eng, 2-Sil, 3-Coin, 4-Shot, 5-Intro

    if (btns != lastBtns && btns != 0) {
        if (btns & 0x01) { // UP
            menuIndex = (menuIndex == 0) ? menuCount - 1 : menuIndex - 1;
            lcdShowMenu(ledBlinkState);
        }
        if (btns & 0x02) { // DOWN
            menuIndex = (menuIndex + 1) % menuCount;
            lcdShowMenu(ledBlinkState);
        }
        if (btns & 0x10) { // SELECT
            switch (menuIndex) {
                case 0: handleHelicopterLoop(); lcdShowMessage("Heli"); break;
                case 1: handleEngineLoop(); lcdShowMessage("Engine"); break;
                case 2: handleSilence(); lcdShowMessage("Silence"); break;
                case 3: handleCoinUp(); lcdShowMessage("Coin Up"); break;
                case 4: handleShot(); lcdShowMessage("Shot"); break;
                case 5: handleIntro(); lcdShowMessage("Intro"); break;
            }
            delay(1000);
            lcdShowMenu(ledBlinkState);
        }
    }
    lastBtns = btns;

    // Serial command fallback for debug
    if (Serial.available()) {
        char c = Serial.read();
        switch (c) {
            case 'S': case 's': handleSilence(); break;
            case 'R': case 'r': handleReset(); break;
            case 'M': case 'm': handleManualEntry(); break;
            case 'L': case 'l': handleToggleCSV(); break;
            case 'H': case 'h': handleHelicopterLoop(); break;
            case 'E': case 'e': handleEngineLoop(); break;
            case 'G': case 'g': handleShot(); break;
            case 'C': case 'c': handleCoinUp(); break;
            case 'I': case 'i': handleIntro(); break;
            case 'U': case 'u': UnitTestMode(); break;
            default: lcdShowMenu(); break;
        }
    }
}
    
bool helicopterPlaying = false;
void handleHelicopterLoop() {
    if (helicopterPlaying) {
        Serial.println(F("[ACTION] Stopping Helicopter_Loop (0x01)..."));
        sg.SendSoundCommand(0x01);
    }else {
        Serial.println(F("[ACTION] Playing Helicopter_Loop (0x10)..."));
        sg.SendSoundCommand(0x10);
    }

    helicopterPlaying = !helicopterPlaying;
}


bool enginePlaying = false;
void handleEngineLoop() {
    if (enginePlaying) {
        Serial.println(F("[ACTION] Stopping Engine_Loop (0x05)..."));
        sg.SendSoundCommand(0x05);
    }else {
        Serial.println(F("[ACTION] Playing Engine_Loop (0x12)..."));
        sg.SendSoundCommand(0x12);
    }

    enginePlaying = !enginePlaying;
}


void handleSilence() {
    Serial.println(F("[ACTION] Sending SILENCE (00)..."));
    sg.SendSoundCommand(0x00);
}

void handleReset() {
    Serial.println(F("[ACTION] Resetting sound board (0.5s)..."));
    sg.reset();
    Serial.println(F("[DONE] Reset complete."));
    Serial.println();
}

void handleTestSweep() {
    // Looping reset flags are 01 - 0F.
    // It appears there are no sounds after 7F on the Rampage SG board
    Serial.println(F("[ACTION] Starting test sweep (10-7F)..."));
    for (uint16_t v = 0x10; v <= 0x7F; v++) {
        // Abort immediately if key pressed
        if (Serial.available()) {
            char c = Serial.read();
            if (c == 'X' || c == 'x') {
                Serial.println(F("[ABORT] Exiting sweep."));
                return;
            }
        }
        uint8_t host = (v >> 4) & 0x0F;
        uint8_t mask = (1 << host);
        sg.SendSoundCommand((uint8_t)v);
        Serial.println(F("[WAIT] 1 second..."));
        char action = AbortableDelay(1000);
        if (action == 'X' || action == 'x') {
            Serial.println(F("[ABORT] Exiting sweep."));
            return;
        }
        Serial.println(F("[ACTION] Sending SILENCE..."));
        sg.SendSoundCommand(0x00);
        Serial.println(F("[STEP DONE]"));
        Serial.println();
    }
    Serial.println(F("[DONE] Test sweep complete."));
    Serial.println();
    Serial.println(F("===================================="));
    Serial.println(F("           SWEEP SUMMARY            "));
    Serial.println(F("===================================="));
    for (uint8_t host = 0; host < 16; host++) {
        uint16_t mask = (1 << host);
        if (SoundExist & mask) {
            Serial.print(F("Host 0x"));
            Serial.print(host, HEX);
            Serial.print(F("  → Sound played"));
            if (LoopFlags & mask) {
                Serial.print(F(" (looping)"));
            }
            Serial.println();
        }
    }
    Serial.println(F("===================================="));
    Serial.println();
}

void handleManualEntry() {
    Serial.println(F("[INPUT] Enter 2 hex digits (00-7F):"));
    uint8_t val = readHexByteFromSerial();
    Serial.print(F("[ACTION] Sending manual command: 0x"));
    Serial.println(val, HEX);
    sg.SendSoundCommand(val);
}

void handleToggleCSV() {
    csvLogging = !csvLogging;
    Serial.print(F("[INFO] CSV logging is now "));
    Serial.println(csvLogging ? F("ON") : F("OFF"));
    Serial.println();
}

void handleCoinUp() {
    Serial.println(F("[ACTION] Playing Coin Up (0x6A)..."));
    sg.SendSoundCommand(0x6A);
    Serial.println(F("[DONE] Coin Up sound sent."));
    Serial.println();
}
            
void handleShot() {
    Serial.println(F("[ACTION] Playing Shot (0x3B)..."));
    sg.SendSoundCommand(0x3B);
    Serial.println(F("[DONE] Shot sound sent."));
    Serial.println();
}

void handleIntro() {
    Serial.println(F("[ACTION] Playing Level 1 Intro (0x1F)..."));
    sg.SendSoundCommand(0x1F);
    Serial.println(F("[DONE] Intro sound sent."));
    Serial.println();
}

void ShowMenu()
{
    Serial.println(F("===================================="));
    Serial.println(F("  Sounds Good Test Utility  v 1.0   " ));
    Serial.println(F("  For Rampage Roms" ));
    Serial.println(F("===================================="));
    Serial.println(F("Commands:"));
    Serial.println(F("  R - RESET sound board"));
    Serial.println(F("  T - TEST SWEEP (0x01 to 0x7F)"));
    Serial.println(F("      Press 'X' during sweep to abort"));
    Serial.println(F("  M - MANUAL command entry (2 hex digits)"));
    Serial.println(F("  L - TOGGLE CSV logging ON/OFF"));
    Serial.println(F("  U - UNIT TEST MODE"));
    Serial.println();
    Serial.println(F("  S - Send SILENCE (0x00)"));
    Serial.println();
    Serial.println(F("  H - HELICOPTER start / stop (loop)) (0x10) / (0x01)"));
    Serial.println(F("  E - Engine sound start / Stop (loop) (0x12) / (0x05)"));
    Serial.println();
    Serial.println(F("  I - Level 1 Intro (0x1F)"));
    Serial.println(F("  G - Shot SOUND (0x3B)"));
    Serial.println(F("  C - COIN UP SOUND (0x6A)"));
    Serial.println();
    Serial.println(F("===================================="));
    Serial.println();
}

