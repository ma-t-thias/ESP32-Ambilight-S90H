// (C) 2026 Matthias Steis - CC BY-NC-SA 4.0 (Nachbau erlaubt, kommerzielle Nutzung nur mit Erlaubnis), siehe LICENSE.md
#pragma once
#include <Arduino.h>
#include <FastLED.h>

#include "config.h"

// Alles, was die Weboberflaeche einstellen kann und was ueber einen Neustart
// hinweg gespeichert wird.
struct LedState {
  bool on = true;
  uint8_t brightness = 128;  // 0..255
  uint8_t effect = 24;       // Index in die Effektliste (effects.h), ab Werk Hintergrundlicht
  uint32_t fxOff = 0;        // Bit je Effekt: 1 = bei der BOOT-Taste uebersprungen (Web und API waehlen immer alle; neue Effekte sind automatisch an)
  uint8_t palette = 0;       // Index in die Palettenliste (effects.h)
  uint8_t speed = 128;       // 0..255
  uint8_t intensity = 255;   // 0..255, Bedeutung je Effekt (Dichte, Schweiflaenge ...); 255 = 6500 K beim Hintergrundlicht
  CRGB color1 = CRGB(255, 120, 0);
  CRGB color2 = CRGB(0, 80, 255);
  uint16_t maxMilliamps = 0;  // 0 = Startwert aus config.h verwenden
  bool syncEnabled = true;    // Bildsync: Farben von HyperHDR (oder PC-Programmen) annehmen
  bool matterEnabled = false;  // Apple Home & Co. ueber Matter; wirkt nach Neustart
  bool wledOpen = false;       // WLED-Schnittstelle (Home Assistant, WLED-App) ohne Passwort steuerbar
  // Nachtmodus: in der Zeit von..bis (Minuten ab Mitternacht) hoechstens nightBri hell, 0 = aus
  bool nightEnabled = false;
  uint16_t nightFrom = 22 * 60;
  uint16_t nightTo = 7 * 60;
  uint8_t nightBri = 13;  // ca. 5 %
};

namespace settings {
void begin(LedState &state);   // laedt gespeicherte Werte
void markDirty();              // Aenderung merken; gespeichert wird verzoegert
void loop(const LedState &state);  // speichert ~3 s nach der letzten Aenderung

bool loadWifi(String &ssid, String &pass);
void saveWifi(const String &ssid, const String &pass);
void clearWifi();

// Presets der Weboberflaeche als JSON-Text (max. ca. 3 KB)
String loadPresets();
// Matter ein/aus sofort speichern (danach folgt ein Neustart)
void saveMatter(bool enabled);
void savePresets(const String &json);

// Geraetepasswort fuer die Weboberflaeche: beim ersten Start zufaellig erzeugt (8 Zeichen),
// steht im seriellen Monitor (Befehl "info") und laesst sich in der Weboberflaeche aendern.
String devicePassword();
void setDevicePassword(const String &pw);
// Werkseinstellungen: loescht alle gespeicherten Daten (WLAN, Einstellungen, Presets,
// Passwort, Matter-Kopplung) und startet neu. Kehrt nicht zurueck.
void factoryReset();
// Seriennummer aus der Fertigung. Liegt im Bereich "fctry" und bleibt auch bei Werkseinstellungen
// erhalten. Leer, solange keine vergeben ist. Setzen nur ueber USB (Befehl "sn ..."), einmalig;
// force = ueberschreiben (Befehl "sn! ..."). 1-20 Zeichen A-Z a-z 0-9 - _ . (ohne "Ada")
String serialNumber();
bool setSerialNumber(const String &sn, bool force);
// Letztes Selbsttest-Ergebnis, ebenfalls im Bereich "fctry" (fuer Reklamationen nachvollziehbar).
// result -1 = noch keiner, 0 = nicht bestanden, 1 = bestanden; when = Unixzeit (0 = Uhrzeit war unbekannt)
void saveSelftest(bool passed, uint32_t when);
int8_t lastSelftest(uint32_t &when);
}  // namespace settings
