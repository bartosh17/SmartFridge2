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
            background-color: #f4f4f9;
            margin: 0; padding: 0;
        }
        .container {
            margin-top: 30px;
            padding: 20px;
        }
        h2 { color: #333; margin-bottom: 10px; }
        
        /* Styl formularza ręcznego */
        input[type=text] { 
            font-size: 22px; 
            padding: 12px; 
            width: 80%; 
            max-width: 300px; 
            border: 2px solid #ddd;
            border-radius: 5px;
            margin-bottom: 20px;
            letter-spacing: 2px;
            text-align: center;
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
            width: 100%;
            max-width: 330px;
        }
        input[type=submit]:hover { background-color: #45a049; }

        /* Style dla sekcji kamery */
        .camera-btn {
            background-color: #2196F3;
            color: white;
            border: none;
            padding: 12px 20px;
            font-size: 16px;
            border-radius: 5px;
            cursor: pointer;
            margin: 10px 5px;
        }
        .stop-btn { background-color: #f44336; }
        
        #reader { 
            width: 100%; 
            max-width: 400px; 
            margin: 20px auto; 
            border: 2px solid #ddd; 
            border-radius: 5px;
            display: none; /* Domyślnie ukryte */
            background: #000;
        }
        
        .footer { margin-top: 30px; color: #888; font-size: 12px; }
        hr { border: 0; border-top: 1px solid #ddd; margin: 30px auto; max-width: 300px; }
    </style>
</head>
<body>
    <div class="container">
        <h2>Skaner Magazynowy</h2>
        
        <form action="/scan" method="GET">
            <input type="text" name="ean" pattern="\d{13}" maxlength="13" title="Kod musi miec dokladnie 13 cyfr" placeholder="Wpisz kod ręcznie..." required autofocus>
            <br>
            <input type="submit" value="WYSLIJ KOD">
        </form>

        <hr>

        <h2>Użyj kamery</h2>
        <button class="camera-btn" onclick="startCamera()">Skanuj kamerą</button>
        <button class="camera-btn stop-btn" onclick="stopCamera()" id="stopBtn" style="display:none;">Zatrzymaj</button>
        
        <p id="cam-status" style="font-size: 14px; color: #666;"></p>
        <div id="reader"></div>

        <div class="footer">Panel sterowania ESP32</div>
    </div>

    <script>
        const html5QrCode = new Html5Qrcode("reader");
        let isScanning = false;

        function onScanSuccess(decodedText, decodedResult) {
            // Po udanym skanie zatrzymaj kamerę i przekieruj
            stopCamera();
            window.location.href = "/scan?ean=" + decodedText;
        }

        function startCamera() {
            if(isScanning) return;
            
            document.getElementById('reader').style.display = "block";
            document.getElementById('stopBtn').style.display = "inline-block";
            document.getElementById('cam-status').innerText = "Uruchamianie kamery...";

            const config = { fps: 10, qrbox: { width: 250, height: 150 } };
            
            // facingMode: "environment" wybiera tylną kamerę w telefonie
            html5QrCode.start({ facingMode: "environment" }, config, onScanSuccess)
            .then(() => {
                isScanning = true;
                document.getElementById('cam-status').innerText = "Nakieruj kamerę na kod kreskowy";
            })
            .catch(err => {
                document.getElementById('cam-status').innerText = "Błąd kamery: " + err;
                document.getElementById('reader').style.display = "none";
            });
        }

        function stopCamera() {
            if(!isScanning) return;
            
            html5QrCode.stop().then(() => {
                document.getElementById('reader').style.display = "none";
                document.getElementById('stopBtn').style.display = "none";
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