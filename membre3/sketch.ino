/*
 * ============================================================
 *  PROJET SERRE INTELLIGENTE - PHASE 2 (Simulation Wokwi)
 *  MEMBRE 3 : Actionneurs et commande électrique
 * ============================================================
 *  Contenu :
 *   - Ventilateur  -> LED verte (GPIO 25)
 *   - Pompe        -> LED bleue (GPIO 26)
 *   - Relais       -> GPIO 5  (suit l'état de la pompe)
 *   - Servomoteur  -> GPIO 18 (ouverture / fermeture de la fenêtre)
 *
 *  Fonctions communes (pour l'intégration par le Membre 5) :
 *     void commanderVentilateur(bool etat);
 *     void commanderPompe(bool etat);
 *     void commanderServo(int angle);
 *
 *  Commandes via le moniteur série (115200 bauds) :
 *     V1 / V0   -> ventilateur ON / OFF
 *     P1 / P0   -> pompe ON / OFF
 *     S<angle>  -> servo, ex : S90  (0 à 180)
 *     T         -> lancer le test automatique
 *     E         -> afficher les états
 *     ?         -> aide
 * ============================================================
 */

#include <Arduino.h>
#include <ESP32Servo.h>

// ---------------- BROCHES (à valider avec le Membre 5) ----------------
#define PIN_VENTILATEUR 25   // LED verte
#define PIN_POMPE       26   // LED bleue
#define PIN_RELAIS       5   // Module relais
#define PIN_SERVO       18   // Signal servomoteur

// ---------------- PARAMÈTRES ----------------
#define RELAIS_ACTIF_NIVEAU HIGH         // HIGH = relais collé
#define SERVO_ANGLE_FERME     0
#define SERVO_ANGLE_OUVERT   90
#define POMPE_DUREE_MAX_MS 60000UL       // sécurité : arrêt auto après 60 s

// ---------------- ÉTAT DES ACTIONNEURS ----------------
bool etatVentilateur = false;
bool etatPompe       = false;
int  angleServo      = SERVO_ANGLE_FERME;
unsigned long debutPompe = 0;

Servo servoFenetre;

// ---------------- PROTOTYPES ----------------
void initActionneurs();
void commanderVentilateur(bool etat);
void commanderPompe(bool etat);
void commanderServo(int angle);
void afficherEtats();
void afficherAide();
void testAutomatique();
void traiterCommandesSerie();
void verifierSecuritePompe();

// ============================================================
void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println();
  Serial.println("=== Serre intelligente - Partie 3 : Actionneurs ===");

  initActionneurs();
  afficherAide();
  testAutomatique();      // petit test au démarrage
  afficherEtats();
}

void loop() {
  traiterCommandesSerie();
  verifierSecuritePompe();
}

// ============================================================
//  INITIALISATION
// ============================================================
void initActionneurs() {
  pinMode(PIN_VENTILATEUR, OUTPUT);
  pinMode(PIN_POMPE, OUTPUT);
  pinMode(PIN_RELAIS, OUTPUT);

  servoFenetre.setPeriodHertz(50);
  servoFenetre.attach(PIN_SERVO, 500, 2400);

  // Tout à l'arrêt au démarrage
  commanderVentilateur(false);
  commanderPompe(false);
  commanderServo(SERVO_ANGLE_FERME);
}

// ============================================================
//  COMMANDES DES ACTIONNEURS
// ============================================================
void commanderVentilateur(bool etat) {
  etatVentilateur = etat;
  digitalWrite(PIN_VENTILATEUR, etat ? HIGH : LOW);
  Serial.printf("[ACTION] Ventilateur : %s\n", etat ? "ON" : "OFF");
}

void commanderPompe(bool etat) {
  etatPompe = etat;
  digitalWrite(PIN_POMPE, etat ? HIGH : LOW);
  digitalWrite(PIN_RELAIS, etat ? RELAIS_ACTIF_NIVEAU : !RELAIS_ACTIF_NIVEAU);
  if (etat) debutPompe = millis();
  Serial.printf("[ACTION] Pompe       : %s\n", etat ? "ON" : "OFF");
}

void commanderServo(int angle) {
  angle = constrain(angle, 0, 180);
  angleServo = angle;
  servoFenetre.write(angle);
  Serial.printf("[ACTION] Servo       : %d degres\n", angle);
}

// ============================================================
//  SÉCURITÉ LOCALE
// ============================================================
void verifierSecuritePompe() {
  if (etatPompe && (millis() - debutPompe > POMPE_DUREE_MAX_MS)) {
    Serial.println("[SECURITE] Duree max pompe depassee -> arret automatique");
    commanderPompe(false);
  }
}

// ============================================================
//  AFFICHAGE
// ============================================================
void afficherEtats() {
  Serial.println("--------- ETATS ACTIONNEURS ---------");
  Serial.printf(" Ventilateur : %s\n", etatVentilateur ? "ON" : "OFF");
  Serial.printf(" Pompe       : %s\n", etatPompe ? "ON" : "OFF");
  Serial.printf(" Relais      : %s\n", etatPompe ? "ACTIF" : "REPOS");
  Serial.printf(" Servo       : %d degres\n", angleServo);
  Serial.println("-------------------------------------");
}

void afficherAide() {
  Serial.println("Commandes : V1 V0 | P1 P0 | S<angle> | T (test) | E (etats) | ? (aide)");
}

// ============================================================
//  TEST AUTOMATIQUE (vérifie les états ON/OFF)
// ============================================================
void testAutomatique() {
  Serial.println(">>> Debut du test automatique <<<");

  commanderVentilateur(true);  delay(1000);
  commanderVentilateur(false); delay(500);

  commanderPompe(true);        delay(1000);
  commanderPompe(false);       delay(500);

  commanderServo(SERVO_ANGLE_OUVERT);  delay(1000);
  commanderServo(SERVO_ANGLE_FERME);   delay(1000);

  Serial.println(">>> Fin du test automatique <<<");
}

// ============================================================
//  COMMANDES PAR LE MONITEUR SÉRIE
// ============================================================
void traiterCommandesSerie() {
  if (!Serial.available()) return;

  String cmd = Serial.readStringUntil('\n');
  cmd.trim();
  cmd.toUpperCase();
  if (cmd.length() == 0) return;

  if      (cmd == "V1") commanderVentilateur(true);
  else if (cmd == "V0") commanderVentilateur(false);
  else if (cmd == "P1") commanderPompe(true);
  else if (cmd == "P0") commanderPompe(false);
  else if (cmd[0] == 'S' && cmd.length() > 1) commanderServo(cmd.substring(1).toInt());
  else if (cmd == "T")  testAutomatique();
  else if (cmd == "E")  afficherEtats();
  else if (cmd == "?")  afficherAide();
  else Serial.println("Commande inconnue. Tapez ? pour l'aide.");
}
