#ifndef WEBPAGE_H
#define WEBPAGE_H

#include <Arduino.h>

const char index_html[] PROGMEM = R"rawliteral(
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
)rawliteral";

#endif