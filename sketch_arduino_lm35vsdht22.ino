#include "DHT.h"
#include <math.h>

#define DHTPIN 2
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

const int lm35Pin = A2;

// ===== CAMBIA ESTO =====
// true  = modo CSV (guardar en PC)
// false = modo Plotter (graficar en Arduino IDE)
bool modoCSV = true;

void setup() {
  Serial.begin(9600);
  pinMode(lm35Pin, INPUT);
  dht.begin();

  delay(2000);

  Serial.println("INICIANDO SISTEMA...");

  if (modoCSV) {
    Serial.println("LM35_C,DHT22_C,Error_C,LM35_F,DHT22_F,Error_F,Humedad");
  } else {
    Serial.println("Modo Plotter activado");
  }
}

void loop() {
  delay(2000);

  float humedad = dht.readHumidity();
  float dhtC = dht.readTemperature();
  float dhtF = dht.readTemperature(true);

  if (isnan(humedad) || isnan(dhtC) || isnan(dhtF)) {
    Serial.println("ERROR_DHT");
    return;
  }

  int valorLM35 = analogRead(lm35Pin);

  float voltaje = valorLM35 * (5.0 / 1023.0);
  float lm35C = voltaje * 100.0;
  float lm35F = (lm35C * 9.0 / 5.0) + 32.0;

  float errorC = fabs(lm35C - dhtC);
  float errorF = fabs(lm35F - dhtF);

  if (modoCSV) {
    Serial.print(lm35C, 2); Serial.print(",");
    Serial.print(dhtC, 2); Serial.print(",");
    Serial.print(errorC, 2); Serial.print(",");
    Serial.print(lm35F, 2); Serial.print(",");
    Serial.print(dhtF, 2); Serial.print(",");
    Serial.print(errorF, 2); Serial.print(",");
    Serial.println(humedad, 1);
  }

  else {
    Serial.print("LM35_C:");
    Serial.print(lm35C, 2);
    Serial.print("\t");

    Serial.print("DHT22_C:");
    Serial.print(dhtC, 2);
    Serial.print("\t");

    Serial.print("Error_C:");
    Serial.print(errorC, 2);
    Serial.print("\t");

    Serial.print("LM35_F:");
    Serial.print(lm35F, 2);
    Serial.print("\t");

    Serial.print("DHT22_F:");
    Serial.print(dhtF, 2);
    Serial.print("\t");

    Serial.print("Error_F:");
    Serial.print(errorF, 2);
    Serial.print("\t");

    Serial.print("Humedad:");
    Serial.println(humedad, 1);
  }
}