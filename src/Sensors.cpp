#include <Arduino.h>
#include "Config.h"

unsigned long lastSensorTime = 0;
void sendAirQualityToSinric(String deviceId, int rawValue);

void setupSensors() {
  pinMode(PIN_MQ3, INPUT);
  pinMode(PIN_MQ135, INPUT);
}

void handleSensors() {
  if (millis() - lastSensorTime > SENSOR_INTERVAL) {
    lastSensorTime = millis();
    
    int valMQ3 = analogRead(PIN_MQ3);
    int valMQ135 = analogRead(PIN_MQ135);
    
    Serial.print("MQ-3: "); Serial.println(valMQ3);
    Serial.print("MQ-135: "); Serial.println(valMQ135);
    
    sendAirQualityToSinric(DEV_ID_MQ3, valMQ3);
    sendAirQualityToSinric(DEV_ID_MQ135, valMQ135);
  }
}
