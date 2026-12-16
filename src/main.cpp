// (C) 2026 Matthias Steis - CC BY-NC-SA 4.0 (Nachbau erlaubt, kommerzielle Nutzung nur mit Erlaubnis), siehe LICENSE.md
// ESP32-Ambilight fuer den Samsung S90H 65": WLAN-Steuerung fuer einen WS2812B-Streifen
// hinten am Fernseher. Bilddaten kommen von HyperHDR (Raspberry Pi mit HDMI-Grabber) per
// DDP oder WLED-UDP; ohne Bilddaten laufen eigene Effekte (ab Werk Hintergrundlicht).
// Board: ESP32-C6-DevKitC-1-N8. Schaltung: docs/hardware/
// Abgeleitet aus der Firmware des ESP32-LED-Kopfhoererstaenders (gleicher Autor).
#include <Arduino.h>
#include <FastLED.h>
#include <esp_mac.h>

#include "config.h"
#include "fw_version.h"
#include "effects.h"
#include "net.h"
#include "matter_dev.h"
#include "realtime.h"
#include "selftest.h"
#include "status.h"
#include "state.h"

namespace {
CRGB leds[LED_COUNT];
LedState state;

constexpr uint32_t FRAME_MS = 16;       // ca. 60 Bilder pro Sekunde
constexpr uint8_t FADE_STEP = 8;        // weiches Ein-/Ausschalten
uint8_t outputLevel = 0;                // tatsaechliche Helligkeit, laeuft auf Zielwert zu
uint32_t lastFrame = 0;

// BOOT-Taster
constexpr uint32_t DEBOUNCE_MS = 40;
constexpr uint32_t LONG_PRESS_MS = 5000;      // loslassen: WLAN-Daten loeschen
constexpr uint32_t FACTORY_PRESS_MS = 10000;  // weiter halten: Werkseinstellungen
bool btnDown = false;
uint32_t btnSince = 0;
bool longHandled = false;

void applyPowerLimit() { FastLED.setMaxPowerInVoltsAndMilliamps(5, state.maxMilliamps); }

void onWebChange(bool effectChanged) {
  if (effectChanged) effects::reset();
  applyPowerLimit();
  settings::markDirty();
}

// Naechster Effekt (und einschalten): kurzer Tastendruck
void nextEffect() {
  state.on = true;
  // Abgewaehlte Effekte (Web: Einstellungen) ueberspringen; sind alle abgewaehlt, gilt jeder
  bool any = (~state.fxOff & effects::validMask()) != 0;
  for (uint8_t i = 0; i < effects::COUNT; i++) {
    state.effect = (state.effect + 1) % effects::COUNT;
    if (!any || !((state.fxOff >> state.effect) & 1)) break;
  }
  effects::reset();
  settings::markDirty();
}

void handleButton() {
  bool pressed = digitalRead(BUTTON_PIN) == LOW;
  uint32_t now = millis();
  if (pressed && !btnDown && now - btnSince > DEBOUNCE_MS) {
    btnDown = true;
    btnSince = now;
    longHandled = false;
  } else if (pressed && btnDown && !longHandled && now - btnSince > LONG_PRESS_MS) {
    longHandled = true;
    Serial.println("Loslassen: WLAN-Reset (weiter halten bis 10 s: Werkseinstellungen)");
  } else if (pressed && btnDown && longHandled && now - btnSince > FACTORY_PRESS_MS) {
    status::message("Werksreset", "Neustart...");
    delay(800);
    settings::factoryReset();
  } else if (!pressed && btnDown && now - btnSince > DEBOUNCE_MS) {
    btnDown = false;
    btnSince = now;
    if (longHandled) return net::resetWifiAndRestart();
    if (status::confirming()) status::answerUpdate(true);  // Firmware-Update erlauben
    else if (!state.on) {                                   // aus: erst nur einschalten
      state.on = true;
      settings::markDirty();
    } else nextEffect();
  }
}

// Befehle ueber USB (serieller Monitor, 115200 Baud)
void onSerialCommand(const String &raw) {
  String cmd = raw;
  cmd.trim();
  if (cmd == "selftest" || cmd == "selbsttest") {
    if (selftest::running()) Serial.println("Der Selbsttest laeuft schon.");
    else selftest::start();
  } else if (cmd == "sn") {
    String sn = settings::serialNumber();
    Serial.printf("Seriennummer: %s\n", sn.length() ? sn.c_str() : "(keine)");
  } else if (cmd.startsWith("sn ") || cmd.startsWith("sn! ")) {
    bool force = cmd[2] == '!';
    String v = cmd.substring(force ? 4 : 3);
    v.trim();
    if (settings::setSerialNumber(v, force)) Serial.printf("Seriennummer gespeichert: %s\n", v.c_str());
    else if (settings::serialNumber().length() && !force)
      Serial.println("Seriennummer ist schon vergeben. Ueberschreiben mit: sn! <neue Nummer>");
    else Serial.println("Ungueltig: 1-20 Zeichen A-Z a-z 0-9 - _ . (ohne \"Ada\")");
  } else if (cmd == "info") {
    uint8_t m[6];
    esp_read_mac(m, ESP_MAC_WIFI_STA);  // fest im Chip, auch ohne eingeschaltetes WLAN
    String sn = settings::serialNumber();
    status::NetInfo n = net::info();
    Serial.printf("Firmware %s, Board %s, Seriennummer %s, MAC %02X:%02X:%02X:%02X:%02X:%02X\n", FW_FULL, BOARD_TAG,
                  sn.length() ? sn.c_str() : "(keine)", m[0], m[1], m[2], m[3], m[4], m[5]);
    Serial.printf("WLAN %s, IP %s, Geraetepasswort %s\n", n.ssid.c_str(), n.ip.c_str(),
                  settings::devicePassword().c_str());
    Serial.printf("LEDs %u (links %u, oben %u, rechts %u, unten %u)\n", LED_COUNT, LEDS_LEFT, LEDS_TOP, LEDS_RIGHT,
                  LEDS_BOTTOM);
  } else {
    Serial.println("Befehle: selftest | info | sn | sn <Nummer> | sn! <Nummer>");
  }
}
}  // namespace

void setup() {
  Serial.setRxBufferSize(2048);  // Platz fuer ganze Adalight-Rahmen (USB)
  Serial.begin(115200);
  delay(200);
  Serial.println("\nAmbilight startet, Firmware " FW_FULL);

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  status::begin();
  settings::begin(state);
  Serial.printf("Geraetepasswort fuer die Weboberflaeche: %s\n", settings::devicePassword().c_str());

  FastLED.addLeds<WS2812B, LED_PIN, LED_COLOR_ORDER>(leds, LED_COUNT).setCorrection(UncorrectedColor);  // HyperHDR kalibriert selbst; Hintergrundlicht-Stuetzwerte sind unkorrigiert gerechnet
  applyPowerLimit();
  FastLED.setBrightness(0);
  FastLED.clear(true);

  net::setLeds(leds, LED_COUNT);
  net::begin(state, onWebChange);
  realtime::onSerialLine(onSerialCommand);
  String sn = settings::serialNumber();
  Serial.printf("Seriennummer: %s (Befehle: hilfe)\n", sn.length() ? sn.c_str() : "(keine)");
}

// Selbsttest: LEDs und Taste gehoeren dem Test, Netz und Weboberflaeche laufen weiter
void loopSelftest() {
  net::loop();
  realtime::loop(false);  // liest weiter USB-Befehle, verwirft Lichtdaten
  bool btn = digitalRead(BUTTON_PIN) == LOW;
  uint32_t now = millis();
  if (now - lastFrame >= FRAME_MS) {
    lastFrame = now;
    selftest::loop(leds, LED_COUNT, btn);
    FastLED.setBrightness(selftest::brightness());
    FastLED.show();
  }
  if (!selftest::running()) {  // fertig: Taste neu einlesen, Helligkeit weich auf den Zustand
    btnDown = longHandled = false;
    btnSince = now;
    outputLevel = 0;
  }
}

void loop() {
  if (selftest::running()) return loopSelftest();
  net::loop();
  realtime::loop(state.syncEnabled);
  handleButton();
  settings::loop(state);

  if (state.matterEnabled && matterdev::available() && !matterdev::started() && net::info().connected) matterdev::begin(state);
  bool fxCh = false;
  if (matterdev::loop(state, fxCh)) onWebChange(fxCh);

  uint32_t now = millis();
  if (now - lastFrame >= FRAME_MS) {
    lastFrame = now;
    // Reihenfolge: Bildsync (HyperHDR per WLAN oder USB) vor eigenen Effekten.
    bool live = state.syncEnabled && realtime::active();
    if (live) realtime::copyTo(leds, LED_COUNT);
    else effects::render(leds, LED_COUNT, state, now);

    // Nachtmodus: hoechstens die Nacht-Helligkeit; der Uebergang laeuft langsam (ca. 10 s).
    // Beim Bildsync gilt er nicht: wer nachts fernsieht, will das Ambilight sehen.
    static bool night = false;
    static uint32_t nightChecked = 0;
    static bool firstCheck = true;
    if (firstCheck || now - nightChecked >= 1000) {
      firstCheck = false;
      nightChecked = now;
      night = net::nightActive(state) || (state.nightEnabled && !net::clockKnown() && now < 30000);
    }
    uint8_t target = state.brightness;
    if (night && !live) target = min(target, state.nightBri);
    if (!state.on) target = 0;
    if (night && !live && outputLevel > target && state.on) {  // sanft herunterdimmen
      static uint32_t lastDim = 0;
      if (now - lastDim >= 40) {
        lastDim = now;
        outputLevel--;
      }
      target = outputLevel;
    }
    if (outputLevel < target) outputLevel = min<int>(target, outputLevel + FADE_STEP);
    else if (outputLevel > target) outputLevel = max<int>(target, outputLevel - FADE_STEP);
    FastLED.setBrightness(outputLevel);
    FastLED.show();
  }

  static uint32_t lastStatus = 0;
  if (now - lastStatus >= 50) {
    lastStatus = now;
    status::loop(net::info());
  }
}
