# Membre 1 - ESP32 et capteur climatique

## Objectif
Simuler sur Wokwi la lecture de la temperature et de l'humidite de l'air
avec un ESP32 et un DHT22, et fournir les mesures aux autres membres.

## Materiel
- ESP32 DevKit
- Capteur DHT22

## Connexions (conformes au cahier des charges, section 7.4)
| DHT22 | ESP32 |
|---|---|
| VCC | 3V3 |
| DATA (SDA) | GPIO4 |
| GND | GND |

GPIO18 est reserve au servomoteur.

## Fonctionnement
Toutes les 2 secondes, `lireCapteursClimat()` lit le DHT22, verifie les valeurs
(temperature de -10 a 60 C, humidite de 0 a 100 %) et met a jour trois variables :

| Variable | Type | Role |
|---|---|---|
| `temperatureAir` | float | Temperature en C (NAN si invalide) |
| `humiditeAir` | float | Humidite de l'air en % (NAN si invalide) |
| `mesureAirValide` | bool | false si erreur de lecture ou hors plage |

Le membre 4 utilise `temperatureAir` et `mesureAirValide` : si la mesure est invalide,
la securite met le ventilateur et la pompe a OFF.

## Tests realises
| Test | Reglage du DHT22 | Resultat attendu |
|---|---|---|
| Normal | 25 C | Temperature 25 C |
| Chaud | 35 C | Temperature 35 C |
| Maintien | 28 C | Temperature 28 C |
| Froid | 26 C | Temperature 26 C |
| Capteur debranche | fil DATA retire | "Mesure invalide" |

(Ajouter les captures d'ecran du moniteur serie.)

## Outils
- Wokwi, Arduino C++, bibliotheques "DHT sensor library" et "Adafruit Unified Sensor"

## Simulation
https://wokwi.com/projects/483792269405073409