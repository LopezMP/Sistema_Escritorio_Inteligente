// This #include statement was automatically added by the Particle IDE.
#include <Adafruit_BusIO_Register.h>

// This #include statement was automatically added by the Particle IDE.
#include <Adafruit_AS7341.h>



#include "Particle.h"
#include <Wire.h>


#define BLYNK_TEMPLATE_ID "TMPL5YaXLS0aV"
#define BLYNK_TEMPLATE_NAME "Sistema de escritorio"
#define BLYNK_AUTH_TOKEN "qR8VUhuBSyGNLdW8fGYpD0Tycqqkq-rb"

SYSTEM_MODE(AUTOMATIC);
SerialLogHandler logHandler(LOG_LEVEL_INFO);

unsigned char buf[20];
unsigned char opt_sensors;
char showTemp = 0, showHum = 0, showLight = 0, showSound = 0, degCorf = 0, showCO2 = 0, showVOC = 0, showPwr = 0, showEvents = 0;
float sampPeriod = 1000;
unsigned long lastSampleTime = 0;
String jsonData = "Sin datos";
int getlight = 0;



void setup() {
    Wire.begin(); 
    Serial.begin(9600);

    Particle.variable("sensor", jsonData);
    Particle.variable("light", getlight);
}


void loop() {
    if (millis() - lastSampleTime >= sampPeriod) {
        lastSampleTime = millis();
        publishSensorData();
    }
}

void publishSensorData() {
    Wire.beginTransmission(0x2A);
    Wire.write(byte(0xC0));
    Wire.write(byte(0x7F)); 
    Wire.endTransmission();
    delay(100);
    
    Wire.beginTransmission(0x2A);
    Wire.write(byte(0x00)); 
    Wire.endTransmission();
    Wire.requestFrom(0x2A, 15);

    unsigned int i = 0;
    while (Wire.available()) {
        buf[i] = Wire.read();
        i++;
    }

    float temperatureC = (buf[1] * 256.0 + buf[2]) / 10.0;
    float temperatureF = ((temperatureC * 9.0) / 5.0) + 32.0;
    float humidity = (buf[3] * 256.0 + buf[4]) / 10.0;
    unsigned int light = (buf[5] * 256.0 + buf[6]);
        getlight = light;
    unsigned int audio = (buf[7] * 256.0 + buf[8]);
    float batVolts = ((buf[9] * 256.0 + buf[10]) / 1024.0) * (3.3 / 0.330);
    unsigned int co2_ppm = (buf[11] * 256.0 + buf[12]);
    unsigned int voc_ppm = (buf[13] * 256.0 + buf[14]);

    jsonData = "{";
    jsonData += "\"t\":\"" + String(BLYNK_AUTH_TOKEN) + "\",";
    jsonData += "\"TemperatureC\":" + String(temperatureC) + ",";
    jsonData += "\"TemperatureF\":" + String(temperatureF) + ",";
    jsonData += "\"Humidity\":" + String(humidity) + ",";
    jsonData += "\"Light\":" + String(light) + ",";
    jsonData += "\"Audio\":" + String(audio) + ",";
    jsonData += "\"BatteryVolts\":" + String(batVolts) + ",";
    jsonData += "\"CO2\":" + String(co2_ppm) + ",";
    jsonData += "\"VOC\":" + String(voc_ppm);
    jsonData += "}";
       


}
