#include "LCD_UI.hpp"


LiquidCrystal lcd(LCD_RS, LCD_EN, LCD_D4, LCD_D5, LCD_D6, LCD_D7);
int menuIndex = 0; // Global for menu navigation

void lcdUiInit() {
    lcd.begin(16, 2);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("SoundsGood Ready");
    pinMode(BTN_UP, INPUT_PULLUP);
    pinMode(BTN_DOWN, INPUT_PULLUP);
    pinMode(BTN_LEFT, INPUT_PULLUP);
    pinMode(BTN_RIGHT, INPUT_PULLUP);
    pinMode(BTN_SELECT, INPUT_PULLUP);
}

int lcdReadButtons() {
    // Return a bitmask of pressed buttons (0 = pressed for INPUT_PULLUP)
    int state = 0;
    if (!digitalRead(BTN_UP))    state |= 0x01;
    if (!digitalRead(BTN_DOWN))  state |= 0x02;
    if (!digitalRead(BTN_LEFT))  state |= 0x04;
    if (!digitalRead(BTN_RIGHT)) state |= 0x08;
    if (!digitalRead(BTN_SELECT))state |= 0x10;
    return state;
}

extern bool helicopterPlaying;
extern bool enginePlaying;


void lcdShowMenu(bool blink) {
    lcd.clear();
    char cursor = blink ? '>' : ' ';
    switch (menuIndex) {
        case 0:
            lcd.setCursor(0, 0); lcd.print(cursor); lcd.print("Heli Loop "); lcd.print(helicopterPlaying ? "*" : " ");
            lcd.setCursor(0, 1); lcd.print(" Engine Loop"); lcd.print(enginePlaying ? "*" : " ");
            break;
        case 1:
            lcd.setCursor(0, 0); lcd.print(" Heli Loop"); lcd.print(helicopterPlaying ? "*" : " ");
            lcd.setCursor(0, 1); lcd.print(cursor); lcd.print("Engine Loop "); lcd.print(enginePlaying ? "*" : " ");
            break;
        case 2:
            lcd.setCursor(0, 0); lcd.print(cursor); lcd.print("Silence");
            lcd.setCursor(0, 1); lcd.print(" Coin Up");
            break;
        case 3:
            lcd.setCursor(0, 0); lcd.print(" Silence");
            lcd.setCursor(0, 1); lcd.print(cursor); lcd.print("Coin Up");
            break;
        case 4:
            lcd.setCursor(0, 0); lcd.print(cursor); lcd.print("Shot");
            lcd.setCursor(0, 1); lcd.print(" Intro");
            break;
        case 5:
            lcd.setCursor(0, 0); lcd.print(" Shot");
            lcd.setCursor(0, 1); lcd.print(cursor); lcd.print("Intro");
            break;
    }
}

void lcdShowMessage(const char* msg) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(msg);
}
