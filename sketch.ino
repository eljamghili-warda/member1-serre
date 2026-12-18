
#include "DHT.h"

// Configuration du capteur
#define DHT_PIN 18
#define DHT_TYPE DHT22

// Création de l'objet DHT
DHT dht(DHT_PIN, DHT_TYPE);

void setup() {
  Serial.begin(115200);

  dht.begin();

  Serial.println("Demarrage du systeme...");
  Serial.println("Lecture du capteur DHT22");
}

void loop() {
  // Lecture des mesures
  float temperature = dht.readTemperature();
  float humidite = dht.readHumidity();

  // Vérification des données
  if (isnan(temperature) || isnan(humidite)) {
    Serial.println("Erreur de lecture du DHT22 !");
    delay(2000);
    return;
  }

  // Affichage des résultats
  Serial.print("Temperature : ");
  Serial.print(temperature);
  Serial.println(" °C");

  Serial.print("Humidite : ");
  Serial.print(humidite);
  Serial.println(" %");

  Serial.println("----------------------");

  delay(2000);
}
