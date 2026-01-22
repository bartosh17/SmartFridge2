#ifndef WEBPAGE_H
#define WEBPAGE_H

#include <Arduino.h>

const char index_html[] PROGMEM = R"html(
<!DOCTYPE HTML>
<html>
<head>
    <title>Skaner Produktow</title>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <meta charset="UTF-8">
    <script src="https://unpkg.com/html5-qrcode" type="text/javascript"></script>
    <style>
        body { 
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; 
            text-align: center; 
            background-color: #f0f2f5; /* Nieco ciemniejsze tło strony dla kontrastu */
            margin: 0; padding: 0;
            display: flex;
            flex-direction: column;
            min-height: 100vh;
        }

        /* --- SEKCJA GÓRNA (KAMERA) - DUŻA --- */
        .section-top {
            flex: 2; /* Zajmuje 2 części dostępnego miejsca */
            min-height: 60vh; /* Minimalnie 60% wysokości ekranu */
            background-color: #ffffff;
            padding: 20px;
            display: flex;
            flex-direction: column;
            justify-content: center;
            align-items: center;
            box-shadow: 0 4px 6px rgba(0,0,0,0.1); /* Cień dla wyróżnienia */
            border-bottom-left-radius: 20px;
            border-bottom-right-radius: 20px;
            z-index: 10;
        }

        /* --- SEKCJA DOLNA (RĘCZNA) - MNIEJSZA --- */
        .section-bottom {
            flex: 1; /* Zajmuje 1 część miejsca */
            padding: 20px;
            display: flex;
            flex-direction: column;
            justify-content: center;
        }

        h2 { margin: 0 0 10px 0; color: #333; }
        
        /* Styl formularza ręcznego (bardziej kompaktowy) */
        .manual-form input[type=text] { 
            font-size: 18px; /* Mniejsza czcionka niż wcześniej */
            padding: 10px; 
            width: 80%; 
            max-width: 300px; 
            border: 2px solid #ccc;
            border-radius: 5px;
            margin-bottom: 10px; /* Mniejszy odstęp */
            letter-spacing: 2px;
            text-align: center;
        }
        .manual-form input[type=submit] { 
            background-color: #607D8B; /* Szary/Niebieski - mniej agresywny kolor */
            color: white; 
            border: none; 
            padding: 12px 30px;
            font-size: 16px;
            border-radius: 5px;
            cursor: pointer; 
            width: 100%;
            max-width: 330px;
        }

        /* Style dla przycisków kamery (Powiększone) */
        .camera-btn {
            background-color: #2ecc71;
            color: white;
            border: none;
            padding: 15px 40px; /* Większy przycisk */
            font-size: 18px;
            border-radius: 30px; /* Bardziej zaokrąglone */
            cursor: pointer;
            margin: 10px;
            box-shadow: 0 4px 10px rgba(33, 150, 243, 0.3);
            font-weight: bold;
        }
        .stop-btn { background-color: #f44336; box-shadow: 0 4px 10px rgba(244, 67, 54, 0.3); }
        
        #reader { 
            width: 100%; 
            max-width: 500px; 
            border: none;
            border-radius: 10px;
            display: none; 
            background: #000;
            overflow: hidden; /* Zaokrąglenie rogów wideo */
        }
        
        .footer { margin-top: auto; padding-top: 20px; color: #999; font-size: 11px; }
        .divider { 
            border-top: 1px solid #ddd; 
            width: 50%; 
            margin: 0 auto 20px auto; 
            display: none; /* Ukrywamy linię, bo mamy podział kolorami */
        }
    </style>
</head>
<body>

    <div class="section-top">
        <h2>Skaner Magazynowy</h2>
        
        <div id="reader"></div>
        <p id="cam-status" style="font-size: 14px; color: #666; min-height: 20px; margin: 10px 0;"></p>

        <div>
            <button class="camera-btn" onclick="startCamera()">Skanuj kamerą</button>
            <button class="camera-btn stop-btn" onclick="stopCamera()" id="stopBtn" style="display:none;">Zatrzymaj</button>
        </div>
    </div>

    <div class="section-bottom">
        <h2 style="font-size: 1.2rem; color: #666;">lub wpisz ręcznie</h2>
        
        <form action="/scan" method="GET" class="manual-form">
            <input type="text" name="ean" pattern="\d{13}" maxlength="13" placeholder="Kod EAN (13 cyfr)" required>
            <br>
            <input type="submit" value="WYŚLIJ">
        </form>

        <div class="footer">Panel sterowania ESP32</div>
    </div>

    <script>
        const html5QrCode = new Html5Qrcode("reader");
        let isScanning = false;

        function onScanSuccess(decodedText, decodedResult) {
            stopCamera();
            window.location.href = "/scan?ean=" + decodedText;
        }

        function startCamera() {
            if(isScanning) return;
            
            document.getElementById('reader').style.display = "block";
            document.getElementById('stopBtn').style.display = "inline-block";
            // Ukrywamy przycisk startu, żeby nie przeszkadzał podczas skanowania
            document.querySelector('.camera-btn:not(.stop-btn)').style.display = "none";
            
            document.getElementById('cam-status').innerText = "Uruchamianie kamery...";

            const config = { fps: 10, qrbox: { width: 250, height: 250 } };
            
            html5QrCode.start({ facingMode: "environment" }, config, onScanSuccess)
            .then(() => {
                isScanning = true;
                document.getElementById('cam-status').innerText = "Nakieruj kamerę na kod";
            })
            .catch(err => {
                document.getElementById('cam-status').innerText = "Błąd: " + err;
                document.getElementById('reader').style.display = "none";
                document.querySelector('.camera-btn:not(.stop-btn)').style.display = "inline-block";
            });
        }

        function stopCamera() {
            if(!isScanning) return;
            
            html5QrCode.stop().then(() => {
                document.getElementById('reader').style.display = "none";
                document.getElementById('stopBtn').style.display = "none";
                // Przywracamy przycisk startu
                document.querySelector('.camera-btn:not(.stop-btn)').style.display = "inline-block";
                
                document.getElementById('cam-status').innerText = "";
                isScanning = false;
            }).catch(err => {
                console.log("Stop failed", err);
            });
        }
    </script>
</body>
</html>
)html";


String getConfirmPage(String ean) {
    String html = "<!DOCTYPE html><html><head><meta name='viewport' content='width=device-width, initial-scale=1'>";
    html += "<style>body{font-family:'Segoe UI', sans-serif;text-align:center;margin-top:50px;background-color:#f4f4f9;} .ok{color:#4CAF50;}</style></head><body>";
    html += "<div style='background:white;display:inline-block;padding:30px;border-radius:10px;box-shadow:0 2px 10px rgba(0,0,0,0.1);'>";
    html += "<h1 class='ok'>Odebrano EAN</h1>";
    html += "<h2 style='letter-spacing:2px; font-size: 28px;'>" + ean + "</h2>";
    html += "<p style='color:#555;'>Produkt jest przetwarzany...</p>";
    html += "<br><a href='/' style='background-color:#2196F3;color:white;text-decoration:none;padding:10px 20px;border-radius:5px;'>SKANUJ KOLEJNY</a></div></body></html>";
    return html;
}

String getErrorPage(String message) {
    String html = "<!DOCTYPE html><html><head><meta name='viewport' content='width=device-width, initial-scale=1'>";
    html += "<style>body{font-family:'Segoe UI', sans-serif;text-align:center;margin-top:50px;background-color:#f4f4f9;} .err{color:#f44336;}</style></head><body>";
    html += "<div style='background:white;display:inline-block;padding:30px;border-radius:10px;box-shadow:0 2px 10px rgba(0,0,0,0.1);'>";
    html += "<h2 class='err'>Blad walidacji</h2>";
    html += "<p style='font-size:18px;'>" + message + "</p>";
    html += "<br><a href='/' style='background-color:#2196F3;color:white;text-decoration:none;padding:10px 20px;border-radius:5px;'>WROC</a></div></body></html>";
    return html;
}

#endif