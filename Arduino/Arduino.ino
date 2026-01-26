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

// Handler declarations
void handleHelicopterLoop();
void handleEngineLoop();
void handleSilence();
void handleReset();
void handleTestSweep();
void handleManualEntry();
void handleToggleCSV();
void handleCoinUp();
void handleShot();
void handleIntro();
void ShowMenu();

#ifdef UNIT_TEST_MODE
void UnitTestMode();
#endif

// LCD menu items and handlers
const LCDMenuItem mainMenu[] = {
    {"Helio Loop", handleHelicopterLoop},
    {"Engine Loop", handleEngineLoop},
    {"Silence", handleSilence},
    {"Coin Up", handleCoinUp},
    {"Shot", handleShot},
    {"Intro", handleIntro},
    #ifdef UNIT_TEST_MODE
    {"Unit test", UnitTestMode},
    #endif
};
const int mainMenuCount = sizeof(mainMenu)/sizeof(mainMenu[0]);

void setup()
{
    #ifdef SERIAL_DEBUG
    Serial.begin(115200);
    #endif
    sg.begin();
    sg.reset();

    pinMode(LED_BUILTIN, OUTPUT);
    for (int i = 0; i < 3; i++) {
        digitalWrite(LED_BUILTIN, HIGH);
        delay(200);
        digitalWrite(LED_BUILTIN, LOW);
        delay(200);
    }

    lcdUiInit();
    lcdMenuSetItems(mainMenu, mainMenuCount);
    lcdShowMenu();
    startTime = millis();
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
        lcdBlinkCursor(ledBlinkState);
        startTime = millis();
    }


    // Button-based menu navigation (scrolling, cursor always at 0,0)
    int btn = lcdReadButtons();
    lcdHandleButton(btn);

    // Serial command fallback for debug
    #ifdef SERIAL_DEBUG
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
            #ifdef UNIT_TEST_MODE
            case 'U': case 'u': UnitTestMode(); break;
            #endif
        }
    }
    #endif
}
    
bool helicopterPlaying = false;
void handleHelicopterLoop() {
    if (helicopterPlaying) {
        #ifdef SERIAL_DEBUG
        Serial.println(F("[ACTION] Stopping Helicopter_Loop (0x01)..."));
        #endif
        sg.SendSoundCommand(0x01);
    }else {
        #ifdef SERIAL_DEBUG
        Serial.println(F("[ACTION] Playing Helicopter_Loop (0x10)..."));
        #endif
        sg.SendSoundCommand(0x10);
    }

    helicopterPlaying = !helicopterPlaying;
    lcdShowMenu();
}


bool enginePlaying = false;
void handleEngineLoop() {
    if (enginePlaying) {
        #ifdef SERIAL_DEBUG
        Serial.println(F("[ACTION] Stopping Engine_Loop (0x05)..."));
        #endif
        sg.SendSoundCommand(0x05);
    }else {
        #ifdef SERIAL_DEBUG
        Serial.println(F("[ACTION] Playing Engine_Loop (0x12)..."));
        #endif
        sg.SendSoundCommand(0x12);
    }

    enginePlaying = !enginePlaying;
    lcdShowMenu();
}


void handleSilence() {
    #ifdef SERIAL_DEBUG
    Serial.println(F("[ACTION] Sending SILENCE (00)..."));
    #endif
    sg.SendSoundCommand(0x00);
    #ifdef SERIAL_DEBUG
    Serial.println(F("[DONE] Silence command sent."));
    #endif
   
}

void handleReset() {
    #ifdef SERIAL_DEBUG
    Serial.println(F("[ACTION] Resetting sound board (0.5s)..."));
    #endif
    sg.reset();
    #ifdef SERIAL_DEBUG
    Serial.println(F("[DONE] Reset complete."));
    Serial.println();
    #endif
}

void handleTestSweep() {
    // Looping reset flags are 01 - 0F.
    // It appears there are no sounds after 7F on the Rampage SG board
    #ifdef SERIAL_DEBUG
    Serial.println(F("[ACTION] Starting test sweep (10-7F)..."));
    #endif
    for (uint16_t v = 0x10; v <= 0x7F; v++) {
        // Abort immediately if key pressed
        #ifdef SERIAL_DEBUG
        if (Serial.available()) {
            char c = Serial.read();
            if (c == 'X' || c == 'x') {
                Serial.println(F("[ABORT] Exiting sweep."));
                return;
            }
        }
        #endif
        uint8_t host = (v >> 4) & 0x0F;
        uint8_t mask = (1 << host);
        sg.SendSoundCommand((uint8_t)v);
        #ifdef SERIAL_DEBUG
        Serial.println(F("[WAIT] 1 second..."));
        #endif
        char action = AbortableDelay(1000);
        if (action == 'X' || action == 'x') {
            #ifdef SERIAL_DEBUG
            Serial.println(F("[ABORT] Exiting sweep."));
            #endif
            return;
        }
        #ifdef SERIAL_DEBUG
        Serial.println(F("[ACTION] Sending SILENCE..."));
        #endif
        sg.SendSoundCommand(0x00);
        #ifdef SERIAL_DEBUG
        Serial.println(F("[STEP DONE]"));
        Serial.println();
        #endif
    }
    #ifdef SERIAL_DEBUG
    Serial.println(F("[DONE] Test sweep complete."));
    Serial.println();
    Serial.println(F("===================================="));
    Serial.println(F("           SWEEP SUMMARY            "));
    Serial.println(F("===================================="));
    #endif
    for (uint8_t host = 0; host < 16; host++) {
        uint16_t mask = (1 << host);
        if (SoundExist & mask) {
            #ifdef SERIAL_DEBUG
            Serial.print(F("Host 0x"));
            Serial.print(host, HEX);
            Serial.print(F("  → Sound played"));
            if (LoopFlags & mask) {
                Serial.print(F(" (looping)"));
            }
            Serial.println();
            #endif
        }
    }
    #ifdef SERIAL_DEBUG
    Serial.println(F("===================================="));
    Serial.println();
    #endif
}

void handleManualEntry() {
    #ifdef SERIAL_DEBUG
    Serial.println(F("[INPUT] Enter 2 hex digits (00-7F):"));
    #endif
    uint8_t val = readHexByteFromSerial();
    #ifdef SERIAL_DEBUG
    Serial.print(F("[ACTION] Sending manual command: 0x"));
    Serial.println(val, HEX);
    #endif
    sg.SendSoundCommand(val);
}

void handleToggleCSV() {
    csvLogging = !csvLogging;
    #ifdef SERIAL_DEBUG
    Serial.print(F("[INFO] CSV logging is now "));
    Serial.println(csvLogging ? F("ON") : F("OFF"));
    Serial.println();
    #endif
}

void handleCoinUp() {
    #ifdef SERIAL_DEBUG
    Serial.println(F("[ACTION] Playing Coin Up (0x6A)..."));
    #endif
    sg.SendSoundCommand(0x6A);
    #ifdef SERIAL_DEBUG
    Serial.println(F("[DONE] Coin Up sound sent."));
    Serial.println();
    #endif
}
            
void handleShot() {
    #ifdef SERIAL_DEBUG
    Serial.println(F("[ACTION] Playing Shot (0x3B)..."));
    #endif
    sg.SendSoundCommand(0x3B);
    #ifdef SERIAL_DEBUG
    Serial.println(F("[DONE] Shot sound sent."));
    Serial.println();
    #endif
}

void handleIntro() {
    #ifdef SERIAL_DEBUG
    Serial.println(F("[ACTION] Playing Level 1 Intro (0x1F)..."));
    #endif
    sg.SendSoundCommand(0x1F);
    #ifdef SERIAL_DEBUG
    Serial.println(F("[DONE] Intro sound sent."));
    Serial.println();
    #endif
}

void ShowMenu()
{
    #ifdef SERIAL_DEBUG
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
#ifdef UNIT_TEST_MODE    
    Serial.println(F("  U - UNIT TEST MODE"));
    Serial.println();
#endif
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
    #endif
}

