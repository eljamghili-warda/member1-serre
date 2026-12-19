// ============================================================
// Membre 1 - ESP32 et capteur climatique (DHT22)
// Mesure : temperature et humidite de l'air
// Branchement : DHT22 DATA -> GPIO4 (voir cahier des charges, 7.4)
// ============================================================
#include "DHT.h"

// ---------- Configuration ----------
#define DHT_PIN   4        // GPIO4 (GPIO18 est reserve au servomoteur)
#define DHT_TYPE  DHT22

const unsigned long PERIODE_LECTURE_MS = 2000;  // le DHT22 demande 2 s minimum entre 2 lectures

// Plages valides (definies dans le rapport du membre 4)
const float TEMP_MIN = -10.0;
const float TEMP_MAX = 60.0;
const float HUM_MIN  = 0.0;
const float HUM_MAX  = 100.0;

DHT dht(DHT_PIN, DHT_TYPE);

// ---------- Variables partagees (lues par le membre 4 et le membre 5) ----------
float temperatureAir = NAN;      // en degres C
float humiditeAir    = NAN;      // en %
bool  mesureAirValide = false;   // false si erreur de lecture ou valeur hors plage

unsigned long derniereLecture = 0;

// ---------- Fonctions ----------
// Lit le DHT22, verifie les valeurs et met a jour les variables partagees.
void lireCapteursClimat() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  bool erreur = isnan(t) || isnan(h);
  bool horsPlage = !erreur && (t < TEMP_MIN || t > TEMP_MAX || h < HUM_MIN || h > HUM_MAX);

  if (erreur || horsPlage) {
    temperatureAir = NAN;
    humiditeAir = NAN;
    mesureAirValide = false;
    return;
  }

  temperatureAir = t;
  humiditeAir = h;
  mesureAirValide = true;
}

void afficherMesures() {
  if (!mesureAirValide) {
    Serial.println("Mesure invalide (erreur de lecture ou hors plage)");
  } else {
    Serial.print("Temperature : ");
    Serial.print(temperatureAir);
    Serial.println(" C");
    Serial.print("Humidite air : ");
    Serial.print(humiditeAir);
    Serial.println(" %");
  }
  Serial.println("----------------------");
}

// ---------- Programme principal ----------
void setup() {
  Serial.begin(115200);
  dht.begin();
  Serial.println("Demarrage - lecture du DHT22 (GPIO4)");
}

void loop() {
  // Lecture periodique sans bloquer le programme (pas de delay)
  if (millis() - derniereLecture >= PERIODE_LECTURE_MS) {
    derniereLecture = millis();
    lireCapteursClimat();
    afficherMesures();
  }
}

