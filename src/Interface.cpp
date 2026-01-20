#include <Arduino.h>
#include "Config.h"
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(LCD_ADDR, LCD_COLS, LCD_ROWS);

void setupInterface() {
  // Inicjalizacja LCD
  lcd.init();
  lcd.backlight();
  lcd.clear();
  
  // Komunikat startowy tylko do konsoli
  Serial.println("\n--- START SYSTEMU ---");
  Serial.println("Interfejs LCD: OK");
}

// Ta funkcja obsluguje teraz i LCD, i Serial
void showStatus(String line1, String line2) {
  // 1. Wypisanie do Monitora Portu Szeregowego
  // Format: [LCD] Linia1 | Linia2
  Serial.print("[LCD] ");
  Serial.print(line1);
  if (line2.length() > 0) {
    Serial.print(" | ");
    Serial.println(line2);
  } else {
    Serial.println();
  }

  // 2. Obsluga fizycznego wyswietlacza
  lcd.clear();
  
  lcd.setCursor(0, 0);
  // Przyciecie do 16 znakow, zeby nie rozwalilo ekranu
  String l1_print = line1;
  if(l1_print.length() > 16) l1_print = l1_print.substring(0, 16);
  lcd.print(l1_print);

  lcd.setCursor(0, 1);
  String l2_print = line2;
  if(l2_print.length() > 16) l2_print = l2_print.substring(0, 16);
  lcd.print(l2_print);
}