// (C) 2026 Matthias Steis - CC BY-NC-SA 4.0 (Nachbau erlaubt, kommerzielle Nutzung nur mit Erlaubnis), siehe LICENSE.md
#pragma once
#include <FastLED.h>

// Selbsttest nach dem Aufbau: prueft nacheinander die LEDs (Farben und Lauflicht, Sichtpruefung),
// zeigt die vier Ecken des Streifens zum Abgleich mit HyperHDR (siehe docs/hardware/led-layout.md)
// und wartet auf die BOOT-Taste. Ergebnis im seriellen Monitor, in der Weboberflaeche und unter
// /api/selftest. Start ueber die Weboberflaeche oder den USB-Befehl "selftest".
// Waehrend des Tests gehoeren LEDs und Taste dem Test; WLAN und Weboberflaeche laufen weiter.
namespace selftest {

void start();
bool running();
// Einmal je Durchlauf von loop(): schreibt die LED-Farben (Helligkeit setzt der Test selbst).
// buttonDown = BOOT gerade gedrueckt
void loop(CRGB *leds, uint16_t n, bool buttonDown);
uint8_t brightness();  // Helligkeit fuer die Test-Bilder
String json();         // Stand und letztes Ergebnis fuer die Weboberflaeche

}  // namespace selftest
