// (C) 2026 Matthias Steis - CC BY-NC-SA 4.0 (Nachbau erlaubt, kommerzielle Nutzung nur mit Erlaubnis), siehe LICENSE.md
#pragma once
#include <Arduino.h>

// Rueckmeldung ohne Display: serieller Monitor und die RGB-LED auf dem DevKitC-1 (STATUS_LED_PIN).
//   gruen kurz         Start
//   blau atmend        Einrichtungs-WLAN aktiv
//   gelb blinkend      Firmware-Update wartet auf die BOOT-Taste (60 s)
//   lila               Update laeuft
//   rot                Fehler oder Neustart nach einer Meldung
//   aus                normaler Betrieb (die LED soll hinter dem TV nicht stoeren)
namespace status {

struct NetInfo {
  bool connected = false;
  bool setupAp = false;  // Einrichtungs-WLAN aktiv
  String ip;             // im Einrichtungsmodus die AP-Adresse
  String ssid;
  String detail;   // z. B. Grund des letzten WLAN-Abbruchs
  String detail2;  // Grund des letzten Neustarts
};

void begin();
// Aktualisiert die Status-LED (ca. 20x/s aufrufen)
void loop(const NetInfo &net);
// Meldung vor einem Neustart: serieller Monitor, LED rot
void message(const char *line1, const char *line2);
// Fortschritt eines Updates (0..100 %): serieller Monitor in 10-%-Schritten, LED lila
void updateProgress(uint8_t percent);

// Rueckfrage, bevor ein Firmware-Update aus dem Browser angenommen wird. Bestaetigt wird mit
// einem kurzen Druck auf die BOOT-Taste (durch das Loch im Gehaeusedeckel).
uint32_t askUpdate();           // Frage fuer 60 s stellen; Kennung der Anfrage (0 = laeuft schon)
bool confirming();              // Frage steht gerade
void answerUpdate(bool yes);    // Antwort (BOOT-Taste)
int8_t updateAnswer(uint32_t token);  // 1 = erlaubt (2 min), -1 = nein/abgelaufen, 0 = offen
void clearUpdateAnswer();       // Erlaubnis verbraucht (Upload hat begonnen)

}  // namespace status
