#ifndef CONFIG_H
#define CONFIG_H

// --- 1. KONFIGURACJA SIECI (WIFI) ---
#define WIFI_SSID       "Xiaomi 14T"
#define WIFI_PASS       "twojstarywrowie"

// --- 2. KONFIGURACJA SINRIC PRO ---
#define SINRIC_API_KEY  "2755d9a3-4cf5-4aac-9ec1-6ff7aaad85e3"
#define SINRIC_SECRET   "d909c260-b136-4342-9cb2-162a9166e654-817e240d-6e38-4986-bd84-e5a40e9e2310"
#define DEV_ID_MQ3      "6964d6b1dc90b2c9e074e9c5"
#define DEV_ID_MQ135    "6964d6ee21c7ee0f7e59b305"

// --- 3. KONFIGURACJA GOOGLE SHEETS ---
#define GOOGLE_SHEET_URL "https://script.google.com/macros/s/AKfycbyfUHF4fP1DnJtNzhGmUHQlN2Wm4Ezspe6rONO-EF8aawUNAnUUFwprTuKuQxACYgX6IA/exec"

// --- 4. KONFIGURACJA BLUETOOTH ---
#define BT_DEVICE_NAME  "SmartFridge"

// --- 5. PINOUT I2C (LCD) ---
#define PIN_SDA 21
#define PIN_SCL 22
#define LCD_ADDR 0x27
#define LCD_COLS 16
#define LCD_ROWS 2

// --- 6. PINOUT CZUJNIKÓW (ANALOG ADC1) ---
#define PIN_MQ3   34
#define PIN_MQ135 35
#define SENSOR_INTERVAL 60000

// --- 7. KLAWIATURA ---
#define K_ROW1 13
#define K_ROW2 12
#define K_ROW3 14
#define K_ROW4 27
#define K_COL1 16
#define K_COL2 17
#define K_COL3 25
#define K_COL4 26

#endif
