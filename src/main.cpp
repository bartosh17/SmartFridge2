#include <Arduino.h>
#include "Config.h"
#include <Wire.h>

void setupInterface();
void showStatus(String line1, String line2);
void setupSensors();
void setupNetwork();
void setupLogic();

void handleNetwork();
void handleSensors();
void handleLogic();

void setup() {
  Serial.begin(115200);

  setupInterface();
  showStatus("Start systemu...", "Inicjalizacja...");
  delay(2000);

  setupSensors();
  setupNetwork();
  setupLogic();

  showStatus("GOTOWY", "Czekam na EAN");
}

void loop() {
  handleNetwork(); 
  handleSensors(); 
  handleLogic();   
}
