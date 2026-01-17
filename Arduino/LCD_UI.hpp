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

// Button pins (example, adjust as needed)
#define BTN_UP    A0
#define BTN_DOWN  A1
#define BTN_LEFT  A2
#define BTN_RIGHT A3
#define BTN_SELECT A4

extern LiquidCrystal lcd;

void lcdUiInit();
int lcdReadButtons();
extern int menuIndex;
void lcdShowMenu(bool blink = true);
void lcdShowMessage(const char* msg);

#endif // LCD_UI_HPP
