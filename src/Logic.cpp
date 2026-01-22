#include <Arduino.h>
#include "Config.h"
#include <Keypad.h>
#include <WiFi.h>

void showStatus(String l1, String l2);
bool getWebEan(String &eanOut);
bool checkDatabase(String ean, String &nameOut, String &daysOut);
String getProductName(String ean);
void sendToGoogleSheets(String ean, String nazwa, String dni, String mode);

const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};

byte rowPins[ROWS] = {K_ROW1, K_ROW2, K_ROW3, K_ROW4};
byte colPins[COLS] = {K_COL1, K_COL2, K_COL3, K_COL4};
Keypad kpd = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

enum AppState { STATE_IDLE, STATE_SELECT_MODE, STATE_WAIT_DAYS, STATE_CONFIRM_DB, STATE_MESSAGE };
AppState currentState = STATE_IDLE;

String currentEan = "";
String currentName = "";
String inputDays = "";
unsigned long stateTimer = 0;
const unsigned long MESSAGE_DURATION = 2000;

void goToMessageState(String line1, String line2) {
    showStatus(line1, line2);
    stateTimer = millis();
    currentState = STATE_MESSAGE;
}

void handleLogic() {
    char key = kpd.getKey();

    switch (currentState) {
        case STATE_IDLE: {
            String tempEan;
            if (getWebEan(tempEan)) {
                currentEan = tempEan;
                showStatus("A: Dodaj (+)", "B: Usun (-)");
                stateTimer = millis();
                currentState = STATE_SELECT_MODE;
            }
        } break;

        case STATE_SELECT_MODE:
            if (millis() - stateTimer > 15000) {
                goToMessageState("Czas minal", "");
                return;
            }

            if (key == 'A' || key == '1') {
                showStatus("Szukam w", "zapisanych...");
                String dbName, dbDays;
                
                if (checkDatabase(currentEan, dbName, dbDays)) {
                    currentName = dbName;
                    inputDays = dbDays;
                    showStatus(currentName, "Wazny " + inputDays + " dni OK?");
                    stateTimer = millis();
                    currentState = STATE_CONFIRM_DB;
                } else {
                    showStatus("Nowy produkt", "Pobieram dane...");
                    currentName = getProductName(currentEan);
                    showStatus(currentName, "Ile dni wazny?");
                    inputDays = "";
                    stateTimer = millis();
                    currentState = STATE_WAIT_DAYS;
                }
            } 
            else if (key == 'B' || key == '2') {
                showStatus("Usuwanie...", "Czekaj");
                String dbName, dummy;
                if(checkDatabase(currentEan, dbName, dummy)) {
                    currentName = dbName;
                } else {
                    currentName = getProductName(currentEan);
                }
                sendToGoogleSheets(currentEan, currentName, "0", "OUT");
                goToMessageState("Usunieto -1", currentName);
            }
            break;

        case STATE_CONFIRM_DB:
            if (millis() - stateTimer > 30000) {
                goToMessageState("Nie potwierdzono", "Skanuj ponownie");
                return;
            }

            if (key == '#') {
                showStatus("Dodaje +1", "Zapisywanie...");
                sendToGoogleSheets(currentEan, currentName, inputDays, "IN");
                goToMessageState("Zapisano!", "Stan: +1");
            } else if (key == '*') {
                goToMessageState("Anulowano", "");
            }
            break;

        case STATE_WAIT_DAYS:
            if (millis() - stateTimer > 30000) {
                goToMessageState("Nie wpisano dni", "Skanuj ponownie");
                return;
            }

            if (key) {
                stateTimer = millis();
                if (key >= '0' && key <= '9') {
                    inputDays += key;
                    showStatus("Wazny " + inputDays + " dni", "Zatwierdz #");
                } else if (key == '#') {
                    showStatus("Dodaje +1", "Zapisywanie...");
                    sendToGoogleSheets(currentEan, currentName, inputDays, "IN");
                    goToMessageState("Zapisano!", "Stan: +1");
                } else if (key == '*') {
                    goToMessageState("Anulowano", "Skanuj ponownie");
                }
            }
            break;

        case STATE_MESSAGE:
            if (millis() - stateTimer > MESSAGE_DURATION) {
                currentState = STATE_IDLE;
                String ipDisplay = (WiFi.status() == WL_CONNECTED) ? WiFi.localIP().toString() : "Brak WiFi";
                showStatus("Skanuj Ean", ipDisplay);
            }
            break;
    }
}