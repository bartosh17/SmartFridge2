#include <Arduino.h>
#include "Config.h"
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(LCD_ADDR, LCD_COLS, LCD_ROWS);

void setupInterface() {
  lcd.init();
  lcd.backlight();
  lcd.clear();
}

void showStatus(String line1, String line2) {
  lcd.clear();
  
  lcd.setCursor(0, 0);
  if(line1.length() > 16) line1 = line1.substring(0, 16);
  lcd.print(line1);

  lcd.setCursor(0, 1);
  if(line2.length() > 16) line2 = line2.substring(0, 16);
  lcd.print(line2);
}
