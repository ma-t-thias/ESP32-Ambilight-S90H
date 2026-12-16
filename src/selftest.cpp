// (C) 2026 Matthias Steis - CC BY-NC-SA 4.0 (Nachbau erlaubt, kommerzielle Nutzung nur mit Erlaubnis), siehe LICENSE.md
#include "selftest.h"

#include <time.h>

#include "config.h"
#include "fw_version.h"
#include "state.h"

namespace selftest {

namespace {
enum Step : uint8_t { IDLE, RED, GREEN, BLUE, WHITE, CHASE, CORNERS, BUTTON, RESULT };
constexpr uint32_t COLOR_MS = 1500;    // je Farbe
constexpr uint32_t CHASE_MS = 8000;    // ein Lichtpunkt laeuft einmal ueber den ganzen Streifen
constexpr uint32_t CORNERS_MS = 8000;  // Seiten in eigenen Farben
constexpr uint32_t WAIT_MS = 15000;    // so lange wartet der Test auf die Taste
constexpr uint32_t RESULT_MS = 30000;  // so lange bleibt das Ergebnis stehen (Taste beendet frueher)

Step step = IDLE;
uint32_t stepSince = 0;
bool btnSeen = false;  // Taste war gedrueckt, jetzt aufs Loslassen warten
String rButton = "-";  // "ok" oder "fehlt" (keine Reaktion)
bool done = false, passed = false;

const char *stepName() {
  switch (step) {
    case RED: case GREEN: case BLUE: case WHITE: case CHASE: return "leds";
    case CORNERS: return "corners";
    case BUTTON: return "button";
    case RESULT: return "result";
    default: return "idle";
  }
}

void go(Step s) {
  step = s;
  stepSince = millis();
  btnSeen = false;
  switch (s) {
    case RED: Serial.println("Selbsttest: alle LEDs rot?"); break;
    case GREEN: Serial.println("Selbsttest: alle LEDs gruen?"); break;
    case BLUE: Serial.println("Selbsttest: alle LEDs blau?"); break;
    case WHITE: Serial.println("Selbsttest: alle LEDs weiss? (gleichmaessig bis zum Ende = Einspeisung ok)"); break;
    case CHASE: Serial.println("Selbsttest: Lichtpunkt laeuft einmal rundherum?"); break;
    case CORNERS:
      Serial.println("Selbsttest: Seiten von vorne gesehen: links rot, oben gruen, rechts blau, unten gelb?");
      break;
    case BUTTON: Serial.println("Selbsttest: bitte BOOT-Taste druecken"); break;
    default: break;
  }
}

void finish() {
  done = true;
  passed = rButton == "ok";
  String sn = settings::serialNumber();
  // eine Zeile fuer Pruefprogramme am USB
  Serial.printf("SELBSTTEST %s taste=%s leds=%u sn=%s fw=%s (LEDs: selbst ansehen)\n", passed ? "BESTANDEN" : "FEHLER",
                rButton.c_str(), LED_COUNT, sn.length() ? sn.c_str() : "-", FW_FULL);
  time_t now = time(nullptr);
  settings::saveSelftest(passed, now > 1700000000 ? uint32_t(now) : 0);  // Datum nur mit Uhrzeit aus dem Netz
  step = RESULT;
  stepSince = millis();
  btnSeen = false;
}

// Seiten in eigenen Farben; die erste LED jeder Seite leuchtet weiss (zeigt Anfang und Laufrichtung)
void drawCorners(CRGB *leds, uint16_t n) {
  const uint16_t len[4] = {LEDS_LEFT, LEDS_TOP, LEDS_RIGHT, LEDS_BOTTOM};
  const CRGB col[4] = {CRGB(255, 0, 0), CRGB(0, 255, 0), CRGB(0, 0, 255), CRGB(255, 160, 0)};
  uint16_t i = 0;
  for (uint8_t s = 0; s < 4; s++)
    for (uint16_t k = 0; k < len[s] && i < n; k++, i++) leds[i] = k == 0 ? CRGB::White : col[s];
}
}  // namespace

void start() {
  rButton = "fehlt";
  done = passed = false;
  Serial.println("Selbsttest startet");
  go(RED);
}

bool running() { return step != IDLE; }

uint8_t brightness() { return 60; }  // reicht zum Erkennen, schont Netzteil und Augen

void loop(CRGB *leds, uint16_t n, bool buttonDown) {
  if (step == IDLE) return;
  uint32_t t = millis() - stepSince;
  switch (step) {
    case RED: case GREEN: case BLUE: case WHITE: {
      static const CRGB C[] = {CRGB::Red, CRGB::Green, CRGB::Blue, CRGB::White};
      fill_solid(leds, n, C[step - RED]);
      if (t >= COLOR_MS) go(Step(step + 1));
      break;
    }
    case CHASE: {
      fill_solid(leds, n, CRGB::Black);
      uint16_t i = min<uint32_t>(n - 1, t * n / CHASE_MS);
      leds[i] = CRGB::White;
      if (t >= CHASE_MS) go(CORNERS);
      break;
    }
    case CORNERS:
      drawCorners(leds, n);
      if (t >= CORNERS_MS) go(BUTTON);
      break;
    case BUTTON:
      // Lauflicht in der Mitte oben als Hinweis "Taste druecken"
      fill_solid(leds, n, CRGB::Black);
      leds[LEDS_LEFT + LEDS_TOP / 2] = ((t / 300) & 1) ? CRGB(255, 160, 0) : CRGB::Black;
      if (buttonDown) btnSeen = true;
      else if (btnSeen) rButton = "ok";  // erst nach dem Loslassen weiter
      if (rButton == "ok" || t >= WAIT_MS) finish();
      break;
    case RESULT:
      // gruen bzw. rot leuchten lassen, damit man das Ergebnis auch von vorne sieht
      fill_solid(leds, n, passed ? CRGB(0, 60, 0) : CRGB(60, 0, 0));
      if (buttonDown && t > 400) btnSeen = true;  // nach 0,4 s (Prellen der letzten Taste)
      if ((btnSeen && !buttonDown) || t >= RESULT_MS) {
        step = IDLE;
        fill_solid(leds, n, CRGB::Black);
      }
      break;
    default: break;
  }
}

String json() {
  String j = "{\"running\":" + String(running() ? "true" : "false");
  j += ",\"step\":\"" + String(stepName()) + "\"";
  j += ",\"done\":" + String(done ? "true" : "false");
  j += ",\"passed\":" + String(passed ? "true" : "false");
  j += ",\"button\":\"" + rButton + "\"}";
  return j;
}

}  // namespace selftest
