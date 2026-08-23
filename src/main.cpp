#include <Arduino.h>
#include "DHTesp.h"
// Declaracion para el funcionamiento del Sesnor DHT22
const int DHT_PIN = 15;
DHTesp dhtSensor;
const byte MQ = 34; // pin analogico del sensor MQ

const byte buzzer = 33; // Pin del Buzer
const byte IR = 35; // Pin del Sensor IR

// ----------------------------------------------------------------------------------------

const int muestreoMS = 500;
const int muestreoDHT = 5000;
const int muestreoIR = 5000;
const int muestreoMQ = 5000;
// ----------------------------------------------------------------------------------------
// Estado Interno
int t_ultima_muestra = 0;
float ventana[16];
byte idx_ventana = 0;
byte muestras_validas = 0;
// ----------------------------------------------------------------------------------------


void setup() {
    Serial.begin(115200);
    dhtSensor.setup(DHT_PIN, DHTesp::DHT22);
    analogSetPinAttenuation(PIN_MQ2, ADC_11db);
}

void loop() {
    TempAndHumidity  data = dhtSensor.getTempAndHumidity();
    Serial.println("Temp: " + String(data.temperature, 2) + "°C");
    Serial.println("Humidity: " + String(data.humidity, 1) + "%");
    Serial.println("---");

}
