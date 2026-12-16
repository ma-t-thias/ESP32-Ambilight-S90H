// (C) 2026 Matthias Steis - CC BY-NC-SA 4.0 (Nachbau erlaubt, kommerzielle Nutzung nur mit Erlaubnis), siehe LICENSE.md
#pragma once
#include "status.h"
#include "state.h"

namespace net {

// Callback, wenn die Weboberflaeche etwas aendert (Effektwechsel usw.)
using ChangeHandler = void (*)(bool effectChanged);

void begin(LedState &state, ChangeHandler onChange);
// LED-Puffer fuer die Live-Vorschau in der Weboberflaeche (/api/live)
void setLeds(const CRGB *leds, uint16_t n);
void loop();
status::NetInfo info();
// Loescht WLAN-Daten und startet neu (Taster 5 s halten oder Weboberflaeche)
void resetWifiAndRestart();
// Nachtmodus gerade aktiv (eingeschaltet, Uhrzeit bekannt, jetzt im Zeitfenster)
bool nightActive(const LedState &s);
// Uhrzeit bekannt (per NTP gesetzt)
bool clockKnown();

}  // namespace net
