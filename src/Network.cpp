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
        } else {
            server.send(200, "text/html", "<html><body><h2 style='color:red'>Blad: Kod musi miec 13 znakow!</h2><a href='/'>Wroc</a></body></html>");
        }
    } else {
        server.send(400, "text/plain", "Blad: Brak argumentu EAN");
    }
}

void setupNetwork() {
    WiFi.mode(WIFI_STA);
    showStatus("Laczenie WiFi", String(WIFI_SSID));
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    
    int tries = 0;
    while (WiFi.status() != WL_CONNECTED && tries < 30) {
        delay(500);
        tries++;
    }

    if (WiFi.status() == WL_CONNECTED) {
        showStatus("WiFi polaczone", WiFi.localIP().toString());
        delay(2000); 

        SinricPro.begin(SINRIC_API_KEY, SINRIC_SECRET);
        server.on("/", handleRoot);
        server.on("/scan", handleWebScan);
        server.begin();
    } else {
        showStatus("Blad WiFi", "Restart...");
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
    if (WiFi.status() != WL_CONNECTED) {
        return false;
    }

    HTTPClient http;
    WiFiClientSecure client;
    client.setInsecure();

    String url = String(GOOGLE_SHEET_URL) + "?action=check&ean=" + ean;
    http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS); 

    http.begin(client, url);
    int httpCode = http.GET();
    bool found = false;

    if (httpCode == 200) {
        String payload = http.getString();
        JsonDocument doc;
        DeserializationError error = deserializeJson(doc, payload);

        if (!error) {
            found = doc["found"];
            if (found) {
                nameOut = doc["name"].as<String>();
                daysOut = doc["days"].as<String>();
            }
        }
    }
    
    http.end();
    return found;
}

String getProductName(String ean) {
    if (WiFi.status() != WL_CONNECTED) {
        return "Produkt " + ean;
    }

    WiFiClientSecure client;
    client.setInsecure();
    
    HTTPClient http;
    String url = "https://world.openfoodfacts.org/api/v0/product/" + ean + ".json?fields=product_name";
    
    http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
    http.begin(client, url);
    
    int httpCode = http.GET();
    String nazwa = "Nieznany";

    if (httpCode == 200) {
        String payload = http.getString();
        if (payload.length() > 0) {
            JsonDocument doc;
            DeserializationError error = deserializeJson(doc, payload);
            
            if (!error && doc.containsKey("product")) {
                const char* n = doc["product"]["product_name"];
                if (n) {
                    nazwa = String(n);
                }
            }
        }
    }
    
    http.end();
    return nazwa;
}

void sendToGoogleSheets(String ean, String nazwa, String dni) {
    if (WiFi.status() != WL_CONNECTED) {
        return;
    }
    
    HTTPClient http;
    WiFiClientSecure client;
    client.setInsecure();

    String fullUrl = String(GOOGLE_SHEET_URL) + "?action=add&ean=" + ean + "&nazwa=" + nazwa + "&dni=" + dni;
    fullUrl.replace(" ", "%20");
    
    http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
    http.begin(client, fullUrl);
    http.GET(); 
    http.end();
}

void sendAirQualityToSinric(String deviceId, int rawValue) {
    if (WiFi.status() != WL_CONNECTED) {
        return;
    }
    
    int quality = map(constrain(rawValue, 400, 3000), 400, 3000, 100, 0);
    SinricProAirQualitySensor &sensor = SinricPro[deviceId];
    sensor.sendAirQualityEvent(1, quality); 
}