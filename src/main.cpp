#include "HardwareSerial.h"
#include <Arduino.h>
#include "DHTesp.h"
// Declaracion para el funcionamiento del Sesnor DHT22
const int DHT_PIN = 15;
DHTesp dhtSensor;
const byte MQ = 34; // pin analogico del sensor MQ

const byte buzzer = 33; // Pin del Buzer
const byte IR = 35; // Pin del Sensor IR

const uint8_t  N_FILTRO     = 5;       
const bool     USAR_MEDIANA = false;   // false: media movil | true: mediana

// Constantes de conversion cuentas -> magnitud fisica.
// ORIGEN: hoja de datos del sensor. SUSTITUYAN por las suyas y documenten.
const float V_REF        = 3.3f;       // [V] tension de referencia del ADC
const uint16_t CUENTAS_MAX = 4095;     // ADC de 12 bits: 0 a 4095
const float ESCALA_SENSOR = -0.36f;    // [grados C / V] sensibilidad nominal
const float OFFSET_SENSOR = 0.65f;      // [grados C] a 0 V, segun hoja de datos

// Constantes de la CALIBRACION DE DOS PUNTOS (item 4 de la pauta).
// Se obtienen midiendo, no se copian de otro equipo.
const float M_CAL = 0.968f;            // ganancia  (adimensional)
const float B_CAL = -2.40f;            // offset    [grados C]
// ---------------------------------------------------------------------------
// Estado Interno
int t_ultima_muestra = 0;
float ventana[N_FILTRO];
byte idx_ventana = 0;
int indice = 0;
bool ventana_llena = false;
byte muestras_validas = 0;

//=============================
//INICIO DE DATOS DE MQ-2
//configuracion para MQ-2
const float VC_MV = 5000.0;  
const float RL_KOHM = 2.0;  
//-------------------------------------------
//Funciones Auxiliares para MQ-2
int leer_mv() {                           // promedio de 8 lecturas, en mV
  long suma = 0;                          // calibradas de fabrica
  for (int i = 0; i < 5; i++) suma += analogReadMilliVolts(MQ);
  return (int)(suma / 5);
}

int filtrar(int valor) {                  // media movil de N_FILTRO muestras
  ventana[indice] = valor;
  indice = (indice + 1) % N_FILTRO;
  if (indice == 0) ventana_llena = true;

  int tope = ventana_llena ? N_FILTRO : indice;
  long suma = 0;
  for (int i = 0; i < tope; i++) suma += ventana[i];
  return (int)(suma / tope);
}

float resistencia_kohm(int mv) {          // divisor RS-RL del modulo
  if (mv <= 0) return -1.0;               // lectura invalida
  return RL_KOHM * (VC_MV - mv) / mv;
}
/*
Funcionamiento en loop()
  unsigned long ahora = millis();

  if (ahora - t_previo >= PERIODO_MS) {
    t_previo = ahora;
    n_muestra++;

    int crudo = leer_mv();
    int filtrado = filtrar(crudo);
    float rs = resistencia_kohm(filtrado);

    Serial.printf("%lu,%lu,%d,%d,%.2f\n",
                  n_muestra, ahora / 1000, crudo, filtrado, rs);
*/
//FIN DATOS DE MQ-2
//===========================================================================
//INICIO DE DATOS DE IR
//Configuraciones extras para el funcionamiento del Sensor IR
//  pinMode(PIN_LLAMA, INPUT_PULLUP);       Se declara con INPUT_PULLUP en setuo
// y al ser digital tiene solo dos posibles valores
//=======================================
/*INICIO DE DATOS DEL SESNSOR DHT22*/
/*Funcionamiento el loop (Para toma de medidas)

TempAndHumidity  data = dhtSensor.getTempAndHumidity();
    Serial.println("Temp: " + String(data.temperature, 2) + "°C");
    Serial.println("Humidity: " + String(data.humidity, 1) + "%");
    Serial.println("---");

*/

// --------------------------------------------------------------------------
//Definicion del tiempo de muestreo para cada sensor
const int muestreoMS = 500;
const int muestreoDHT = 2000;
const int muestreoIR = 100;
const int muestreoMQ = 3000;

// ---------------------------------------------------------------------------
//Funcion provisional ya que no hay sensor IR en Wokwi
byte LecturaIR(){ 
    static unsigned long ultimoTiempo = 0;
    static int distancia = 1;
    int lectura = analogRead(IR);
    if (millis() - ultimoTiempo >= muestreoIR){
      ultimoTiempo = millis();
      if (lectura < 4095/2){
        distancia = 1;
      }else if (lectura > 4095/2){
        distancia = 0;
      }
    }
    return distancia;
}

void setup() {
    Serial.begin(115200);
    dhtSensor.setup(DHT_PIN, DHTesp::DHT22);
    analogSetPinAttenuation(MQ, ADC_11db);
    //pinMode(IR, INPUT_PULLUP); 
    pinMode(IR, INPUT);

}

void loop() {

    TempAndHumidity  data = dhtSensor.getTempAndHumidity(); //datos de DHT22
    byte estadoIR = LecturaIR;
    
}
