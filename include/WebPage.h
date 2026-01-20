#ifndef WEBPAGE_H
#define WEBPAGE_H

#include <Arduino.h>

// Zmiana z R"rawliteral(" na R"html(" często uruchamia
// kolorowanie składni w edytorach kodu.
const char index_html[] PROGMEM = R"html(
<!DOCTYPE HTML>
<html>
<head>
    <title>Skaner Produktow</title>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <meta charset="UTF-8">
    <style>
        body { 
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; 
            text-align: center; 
            background-color: #f4f4f9;
            margin: 0; padding: 0;
        }
        .container {
            margin-top: 50px;
            padding: 20px;
        }
        h2 { color: #333; }
        input[type=text] { 
            font-size: 22px; 
            padding: 12px; 
            width: 80%; 
            max-width: 300px; 
            border: 2px solid #ddd;
            border-radius: 5px;
            margin-bottom: 20px;
            letter-spacing: 2px;
        }
        input[type=submit] { 
            background-color: #4CAF50; 
            color: white; 
            border: none; 
            padding: 15px 30px;
            font-size: 18px;
            border-radius: 5px;
            cursor: pointer; 
            transition: background-color 0.3s;
        }
        input[type=submit]:hover {
            background-color: #45a049;
        }
        .footer { margin-top: 30px; color: #888; font-size: 12px; }
        .ok { color: #4CAF50; }
        .err { color: #f44336; }
        a { color: #2196F3; text-decoration: none; font-weight: bold; }
    </style>
</head>
<body>
    <div class="container">
        <h2>Wprowadz kod EAN</h2>
        <form action="/scan" method="GET">
            <input type="text" name="ean" pattern="\d{13}" maxlength="13" title="Kod musi miec dokladnie 13 cyfr" placeholder="13 cyfr EAN..." required autofocus>
            <br>
            <input type="submit" value="WYSLIJ DO URZADZENIA">
        </form>
        <div class="footer">Panel sterowania ESP32</div>
    </div>
</body>
</html>
)html";

String getConfirmPage(String ean) {
    String html = "<!DOCTYPE html><html><head><meta name='viewport' content='width=device-width, initial-scale=1'>";
    html += "<style>body{font-family:sans-serif;text-align:center;margin-top:50px;background-color:#f4f4f9;} .ok{color:#4CAF50;}</style></head><body>";
    html += "<div style='background:white;display:inline-block;padding:30px;border-radius:10px;box-shadow:0 2px 10px rgba(0,0,0,0.1);'>";
    html += "<h1 class='ok'>Odebrano EAN-13</h1>";
    html += "<h2 style='letter-spacing:2px;'>" + ean + "</h2>";
    html += "<p>Produkt jest przetwarzany przez urzadzenie...</p>";
    html += "<p><a href='/' style='color:#2196F3;text-decoration:none;'>SKANUJ KOLEJNY</a></p></div></body></html>";
    return html;
}

String getErrorPage(String message) {
    String html = "<!DOCTYPE html><html><head><meta name='viewport' content='width=device-width, initial-scale=1'>";
    html += "<style>body{font-family:sans-serif;text-align:center;margin-top:50px;background-color:#f4f4f9;} .err{color:#f44336;}</style></head><body>";
    html += "<div style='background:white;display:inline-block;padding:30px;border-radius:10px;box-shadow:0 2px 10px rgba(0,0,0,0.1);'>";
    html += "<h2 class='err'>Blad walidacji</h2>";
    html += "<p>" + message + "</p>";
    html += "<p><a href='/' style='color:#2196F3;text-decoration:none;'>WROC</a></p></div></body></html>";
    return html;
}

#endif