#include <Arduino.h>
const int sensorPin = A0;
const int relePin = 8;
const int ledVerde = 6;
const int ledVermelho = 7;
// Valores calibrados
const int DRY_VALUE = 620; // para solo seco
const int WET_VALUE = 310; // para solo molhado
int lerUmidade() {
  int valor = analogRead(sensorPin);
  return map(valor, DRY_VALUE, WET_VALUE, 0, 100);
}
void setup() {
  pinMode(relePin, OUTPUT);
  pinMode(ledVerde, OUTPUT);
  pinMode(ledVermelho, OUTPUT);
  Serial.begin(9600);
}
void loop() {
  int umidade = lerUmidade();
  Serial.print("Umidade: ");
  Serial.print(umidade);
  Serial.println("%");
  if(umidade < 30) { // Solo seco
    digitalWrite(relePin, HIGH); // Ativa valvula
    digitalWrite(ledVermelho, HIGH);
    digitalWrite(ledVerde, LOW);
   }
  else if(umidade > 70) { // Solo úmido
    digitalWrite(relePin, LOW);
    digitalWrite(ledVermelho, LOW);
    digitalWrite(ledVerde, HIGH);
     }
  delay(10000); // Verifica a cada 10 segundos
}