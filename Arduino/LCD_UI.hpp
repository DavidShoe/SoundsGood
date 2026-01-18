// LCD and button pin assignments for Arduino Mega with 16x2 shield
// Adjust these as needed for your specific shield/button wiring

#ifndef LCD_UI_HPP
#define LCD_UI_HPP

#include <Arduino.h>
#include <LiquidCrystal.h>

// Example pin mapping for a common 16x2 LCD shield
#define LCD_RS 8
#define LCD_EN 9
#define LCD_D4 4
#define LCD_D5 5
#define LCD_D6 6
#define LCD_D7 7


// LCD Keypad Shield uses a resistor ladder on A0
#define LCD_KEYPAD_ANALOG A0

enum LCDButton {
	LCD_BTN_NONE = 0,
	LCD_BTN_RIGHT = 1,
	LCD_BTN_UP = 2,
	LCD_BTN_DOWN = 3,
	LCD_BTN_LEFT = 4,
	LCD_BTN_SELECT = 5
};

int lcdReadButtons();


extern LiquidCrystal lcd;

typedef void (*MenuHandler)();
struct LCDMenuItem {
	const char* label;
	MenuHandler onClick;
};

void lcdUiInit();
int lcdReadButtons();
void lcdShowMenu();
void lcdMenuSetItems(const LCDMenuItem* items, int count);
void lcdHandleButton(int btn);
void lcdBlinkCursor(bool blink);

#endif // LCD_UI_HPP
