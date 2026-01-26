#include "LCD_UI.hpp"



LiquidCrystal lcd(LCD_RS, LCD_EN, LCD_D4, LCD_D5, LCD_D6, LCD_D7);

static const LCDMenuItem* menuItems = nullptr;
static int menuCount = 0;
static int menuIndex = 0; // Index of selected item in menuItems (will always be the top item shown)
void lcdMenuSetItems(const LCDMenuItem* items, int count) {
    menuItems = items;
    menuCount = count;
    menuIndex = 0;
    // Send the new menu items to the debug port
    for(int i = 0; i < count; i++)
    {
         #ifdef SERIAL_DEBUG
         Serial.print(F("[Menu] Item: "));
         Serial.println(menuItems[i].label);
         #endif
    }
}

void lcdUiInit() {
    lcd.begin(16, 2);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(F("SoundsGood Ready"));
    lcd.setCursor(0, 1);
    lcd.print(F("v2.1"));
    for(int i = 10; i > 0; i--) {
        lcd.setCursor(15,1);
        lcd.print(i);
        delay(100);
    }
    lcd.clear();
}

// Typical analog values for DFRobot/SainSmart LCD Keypad Shield
// RIGHT: 0-50, UP: 51-200, DOWN: 201-400, LEFT: 401-600, SELECT: 601-800, NONE: >800
// only read they key every 100ms or so
#define DEBOUNCE_DELAY 100
int lcdReadButtons() {
    static unsigned long lastReadTime = 0;
    static int lastKey = LCD_BTN_NONE;
    unsigned long elapsedTime = millis() - lastReadTime;
    if (elapsedTime <= DEBOUNCE_DELAY)
    {
        return lastKey;
    }
    lastReadTime = millis();

    int adcKeyIn = analogRead(LCD_KEYPAD_ANALOG);
    int newKey = LCD_BTN_NONE;

    if (adcKeyIn < 50)
    {
        #ifdef SERIAL_DEBUG
        Serial.println(F("Right"));
        #endif
       newKey = LCD_BTN_RIGHT;
    }

    if (newKey == LCD_BTN_NONE && adcKeyIn < 200)
    {
        #ifdef SERIAL_DEBUG
        Serial.println(F("Up"));
        #endif
        newKey = LCD_BTN_UP;
    }

    if (newKey == LCD_BTN_NONE && adcKeyIn < 400)
    {
        #ifdef SERIAL_DEBUG
        Serial.println(F("Down"));
        #endif
          newKey = LCD_BTN_DOWN;
    }
    if (newKey == LCD_BTN_NONE && adcKeyIn < 600)
    {  
        #ifdef SERIAL_DEBUG
        Serial.println(F("Left"));
        #endif
        newKey = LCD_BTN_LEFT;
    }
    if (newKey == LCD_BTN_NONE && adcKeyIn < 800)
    {
        #ifdef SERIAL_DEBUG
        Serial.println(F("Select"));
        #endif
        newKey = LCD_BTN_SELECT;
    }

    lastKey = newKey;
    return newKey;
}

extern bool helicopterPlaying;
extern bool enginePlaying;

void lcdBlinkCursor(bool blink) {
    char cursor = blink ? '>' : ' ';
    lcd.setCursor(0, 0);
    lcd.print(cursor);
}

extern void handleHelicopterLoop();
extern void handleEngineLoop();

void lcdShowMenu() {
    if (!menuItems || menuCount == 0)
        return;

    // Always show two items, scroll if needed
    for (int i = 0; i < 2; ++i) {
        int itemIdx = menuIndex + i;
        lcd.setCursor(1, i);
        if (itemIdx >= menuCount) {
            lcd.print(F("                "));
        } else {
            //Clear the line first
            lcd.print(F("                "));
            lcd.setCursor(1, i);
            lcd.print(menuItems[itemIdx].label);
            // Indicate if the sound is playing for loops
            if (menuItems[itemIdx].onClick == handleHelicopterLoop && helicopterPlaying) {
                #ifdef SERIAL_DEBUG
                Serial.println(F("Heli playing"));
                #endif
                lcd.setCursor(15, i);
                lcd.print(F("*"));
            }
            if (menuItems[itemIdx].onClick == handleEngineLoop && enginePlaying) {
                #ifdef SERIAL_DEBUG
                Serial.println(F("Engine playing"));
                #endif
                lcd.setCursor(15, i);
                lcd.print(F("*"));
            }
        }
    }
}

int lastKey = LCD_BTN_NONE;
void lcdHandleButton(int btn) {
    if (!menuItems || menuCount == 0)
        return;

    if (btn == lastKey)
        return; // Debounce
    lastKey = btn;
    int prevIndex = menuIndex;

    // Handle button press
    switch (btn) {
    case LCD_BTN_UP:
    {
        menuIndex--;
    }
    break;

    case LCD_BTN_DOWN:
    {
        menuIndex++;
    }
    break;

    case LCD_BTN_SELECT:
    {
        if (menuIndex >= 0 && menuIndex < menuCount) {
            MenuHandler handler = menuItems[menuIndex].onClick;
            if (handler) {
                handler();
            }
        }
    }
    break;

    default:
        btn = LCD_BTN_NONE;
        break;
    }

    if (prevIndex != menuIndex) {
        // Clamp index
        if (menuIndex < 0)
            menuIndex = menuCount - 1;
        if (menuIndex >= menuCount)
        menuIndex = 0;

        // Update display
        lcdShowMenu();
    }

}