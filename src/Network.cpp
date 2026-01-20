#include <Arduino.h>
#include "Config.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include <SinricPro.h>
#include <SinricProAirQualitySensor.h>
#include <WebServer.h> 
#include "WebPage.h" 

// Pozwalamy network.cpp pisac na ekranie i w konsoli (funkcja z interface.cpp)
extern void showStatus(String l1, String l2);

WebServer server(80);
String incomingWebEan = ""; 
bool newEanAvailable = false;

void handleRoot() {
  server.send(200, "text/html", index_html);
}

void handleWebScan() {
  if (server.hasArg("ean")) {
    incomingWebEan = server.arg("ean");
    incomingWebEan.trim();
    
    if (incomingWebEan.length() == 13) {
        newEanAvailable = true;
        
        String confirmHtml = "<!DOCTYPE html><html><head><meta name='viewport' content='width=device-width, initial-scale=1'><style>body{font-family:sans-serif;text-align:center;margin-top:50px;} .ok{color:green;}</style></head><body>";
        confirmHtml += "<h1 class='ok'>Odebrano EAN-13</h1>";
        confirmHtml += "<h2>" + incomingWebEan + "</h2>";
        confirmHtml += "<p>Sprawdzam baze danych...</p>";
        confirmHtml += "<p><a href='/'>SKANUJ KOLEJNY</a></p></body></html>";
        
        server.send(200, "text/html", confirmHtml);
        
        Serial.println("[WEB] Odebrano kod EAN: " + incomingWebEan);

    } else {
        server.send(200, "text/html", "<html><body><h2 style='color:red'>Blad: Kod musi miec 13 znakow!</h2><a href='/'>Wroc</a></body></html>");
    }
  } else {
    server.send(400, "text/plain", "Blad: Brak argumentu EAN");
  }
}

void setupNetwork() {
  WiFi.mode(WIFI_STA);
  
  showStatus("Laczenie WiFi...", String(WIFI_SSID));
  
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  
  int tries = 0;
  while (WiFi.status() != WL_CONNECTED && tries < 30) {
    delay(500);
    Serial.print("."); 
    tries++;
  }
  Serial.println(); 

  if (WiFi.status() == WL_CONNECTED) {
    showStatus("WiFi OK", WiFi.localIP().toString());
    
    // Logowanie szczegółów sieci
    Serial.print("[NET] IP: "); Serial.println(WiFi.localIP());
    Serial.print("[NET] Maska: "); Serial.println(WiFi.subnetMask());
    Serial.print("[NET] Brama: "); Serial.println(WiFi.gatewayIP());
    Serial.print("[NET] Sila sygnalu (RSSI): "); Serial.print(WiFi.RSSI()); Serial.println(" dBm");

    delay(2000); 

    SinricPro.begin(SINRIC_API_KEY, SINRIC_SECRET);
    server.on("/", handleRoot);
    server.on("/scan", handleWebScan);
    server.begin();
    
    Serial.println("[NET] Serwer HTTP i SinricPro uruchomione");
  } else {
    showStatus("Blad WiFi!", "Restart...");
    delay(5000);
    ESP.restart();
  }
}

void handleNetwork() {
  SinricPro.handle();
  server.handleClient();
}

bool getWebEan(String &eanOut) {
    if (newEanAvailable) {
        eanOut = incomingWebEan;
        newEanAvailable = false;
        incomingWebEan = "";
        return true;
    }
    return false;
}

bool checkDatabase(String ean, String &nameOut, String &daysOut) {
  if (WiFi.status() != WL_CONNECTED) return false;

  HTTPClient http;
  WiFiClientSecure client;
  client.setInsecure();

  String url = String(GOOGLE_SHEET_URL) + "?action=check&ean=" + ean;
  
  Serial.println("[HTTPS] Pytam Google Sheets (Cache)...");
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS); 

  http.begin(client, url);
  int httpCode = http.GET();
  
  bool found = false;

  if (httpCode == 200) {
    String payload = http.getString();
    // Debug: zobaczysz co dokładnie przyszło
    Serial.print("[DEBUG] JSON: "); Serial.println(payload);

    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, payload);

    if (!error) {
      found = doc["found"];
      if (found) {
        // --- TU BYŁ BŁĄD, A TU JEST POPRAWKA ---
        
        // 1. Nazwa to zazwyczaj tekst, ale dla pewności używamy .as<String>()
        nameOut = doc["name"].as<String>();
        
        // 2. Dni to często LICZBA w Excelu/Sheets. 
        // .as<String>() bezpiecznie zamieni liczbę 13 na napis "13"
        daysOut = doc["days"].as<String>();
        
        // ----------------------------------------

        Serial.println("[HTTPS] Znaleziono w cache: " + nameOut);
        Serial.println("[HTTPS] Dni: " + daysOut);
      } else {
        Serial.println("[HTTPS] Nie ma w cache");
      }
    } else {
      Serial.print("[HTTPS] Blad JSON: "); Serial.println(error.c_str());
    }
  } else {
    Serial.print("[HTTPS] Blad polaczenia: "); Serial.println(httpCode);
  }
  
  http.end();
  return found;
}
String getProductName(String ean) {
  if (WiFi.status() != WL_CONNECTED) return "Produkt " + ean;

  WiFiClientSecure client;
  client.setInsecure();
  
  HTTPClient http;
  // Uzywamy filtru serwera ?fields=product_name
  String url = "https://world.openfoodfacts.org/api/v0/product/" + ean + ".json?fields=product_name";
  
  Serial.println("[HTTPS] Pytam OpenFoodFacts...");
  Serial.println("[HTTPS] URL: " + url);

  // ZABEZPIECZENIE: Obsluga przekierowan (301/302)
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  
  http.begin(client, url);
  int httpCode = http.GET();
  Serial.print("[HTTPS] OFF Kod odpowiedzi: "); Serial.println(httpCode);

  String nazwa = "Nieznany";

  if (httpCode == 200) {
    // KROK DIAGNOSTYCZNY: Pobieramy caly tekst odpowiedzi
    String payload = http.getString();
    
    // Wypiszmy to w konsoli - to nam powie WSZYSTKO
    Serial.print("[DEBUG] Payload: "); 
    Serial.println(payload);

    if (payload.length() > 0) {
        JsonDocument doc;
        DeserializationError error = deserializeJson(doc, payload);
        
        if (!error) {
          // Sprawdzamy czy w ogole produkt istnieje (status 1 = znaleziono, 0 = nie znaleziono)
          // Czasami OFF zwraca JSON, ale z informacja ze nie ma produktu
          if (doc.containsKey("product")) {
              const char* n = doc["product"]["product_name"];
              if (n) {
                nazwa = String(n);
                Serial.println("[HTTPS] Znaleziono nazwe: " + nazwa);
              } else {
                Serial.println("[HTTPS] JSON OK, ale pole 'product_name' jest puste (null)");
              }
          } else {
              Serial.println("[HTTPS] JSON OK, ale brak obiektu 'product' (prawdopodobnie bledny EAN)");
          }
        } else {
            Serial.print("[HTTPS] Blad parsowania JSON: "); Serial.println(error.c_str());
        }
    } else {
        Serial.println("[HTTPS] Blad: Odebrano pusty ciag znakow!");
    }
  } else {
      Serial.print("[HTTPS] Blad HTTP OFF: "); Serial.println(httpCode);
  }
  
  http.end();
  return nazwa;
}

void sendToGoogleSheets(String ean, String nazwa, String dni) {
  if (WiFi.status() != WL_CONNECTED) return;
  
  HTTPClient http;
  WiFiClientSecure client;
  client.setInsecure();

  String fullUrl = String(GOOGLE_SHEET_URL) + "?action=add&ean=" + ean + "&nazwa=" + nazwa + "&dni=" + dni;
  fullUrl.replace(" ", "%20");
  
  Serial.println("[HTTPS] Wysylanie danych (SAVE)...");

  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  
  http.begin(client, fullUrl);
  int httpCode = http.GET();
  
  Serial.print("[HTTPS] Kod zapisu: "); Serial.println(httpCode);
  if (httpCode == 200 || httpCode == 302) {
      Serial.println("[HTTPS] Zapis zakonczony sukcesem");
  } else {
      Serial.println("[HTTPS] Mozliwy blad zapisu!");
  }
  
  http.end();
}

void sendAirQualityToSinric(String deviceId, int rawValue) {
  if (WiFi.status() != WL_CONNECTED) return;
  int quality = map(constrain(rawValue, 400, 3000), 400, 3000, 100, 0);
  SinricProAirQualitySensor &sensor = SinricPro[deviceId];
  sensor.sendAirQualityEvent(1, quality); 
}