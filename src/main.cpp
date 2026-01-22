#include <Arduino.h>
#include "Config.h"
#include <Wire.h>
#include <WiFi.h>

void setupInterface();
void showStatus(String line1, String line2);
void setupSensors();
void setupNetwork();
void handleNetwork();
void handleSensors();
void handleLogic();

void setup() {
    setupInterface();
    showStatus("Start systemu", "Inicjalizacja");
    delay(2000);

    setupSensors();
    setupNetwork();

    showStatus("Skanuj Ean", WiFi.localIP().toString());
}

void loop() {
    handleNetwork();
    handleSensors();
    handleLogic();
}