// (C) 2026 Matthias Steis - CC BY-NC-SA 4.0 (Nachbau erlaubt, kommerzielle Nutzung nur mit Erlaubnis), siehe LICENSE.md
#include "status.h"

#include <FastLED.h>
#include <esp_random.h>

#include "config.h"

namespace status {

namespace {
constexpr uint32_t CONFIRM_ASK_MS = 60000;     // so lange wartet die Frage auf die BOOT-Taste
constexpr uint32_t CONFIRM_VALID_MS = 120000;  // so lange gilt eine Erlaubnis (bzw. ein Nein)

bool confirmAskedSet = false;
uint32_t confirmAsked = 0, confirmAnswered = 0;
int8_t confirmAnswer = 0;  // 1 = ja, -1 = nein/abgelaufen, 0 = offen
uint32_t confirmToken = 0;

bool updating = false;   // Update laeuft: LED lila
bool failed = false;     // Meldung vor Neustart: LED rot
uint8_t lastPercent = 255;
uint32_t lastRgb = 0xFFFFFFFF;  // zuletzt geschriebene Farbe (nur bei Aenderung neu schreiben)

void confirmTick() {
  uint32_t now = millis();
  if (!confirmAskedSet) return;
  if (!confirmAnswer && now - confirmAsked >= CONFIRM_ASK_MS) confirmAnswer = -1, confirmAnswered = now;
  if (confirmAnswer == 1 && now - confirmAnswered >= CONFIRM_VALID_MS) confirmAnswer = -1, confirmAnswered = now;
  if (confirmAnswer == -1 && now - confirmAnswered >= CONFIRM_VALID_MS) confirmAskedSet = false, confirmAnswer = 0;
}
bool confirmOpen() {
  confirmTick();
  return confirmAskedSet && !confirmAnswer;
}

void led(uint8_t r, uint8_t g, uint8_t b) {
#if STATUS_LED_PIN >= 0
  uint32_t rgb = (uint32_t(r) << 16) | (uint32_t(g) << 8) | b;
  if (rgb == lastRgb) return;
  lastRgb = rgb;
  rgbLedWrite(STATUS_LED_PIN, r, g, b);  // Arduino-Core 3: WS2812 auf dem Board
#endif
}
}  // namespace

void begin() {
  led(0, 40, 0);  // kurz gruen: Firmware laeuft
}

void loop(const NetInfo &net) {
  uint32_t now = millis();
  if (failed) return led(60, 0, 0);
  if (updating) return led(40, 0, 60);
  if (confirmOpen()) return led(((now / 250) & 1) ? 60 : 0, ((now / 250) & 1) ? 40 : 0, 0);  // gelb blinkend
  if (net.setupAp) {
    uint8_t v = beatsin8(20, 4, 50);  // blau atmend
    return led(0, 0, v);
  }
  if (now < 3000) return;  // Start-Gruen kurz stehen lassen
  led(0, 0, 0);
}

void message(const char *line1, const char *line2) {
  Serial.printf("%s %s\n", line1, line2);
  failed = true;
  led(60, 0, 0);
}

void updateProgress(uint8_t percent) {
  updating = true;
  led(40, 0, 60);
  if (percent / 10 != lastPercent / 10 || lastPercent == 255) Serial.printf("Update %u %%\n", percent);
  lastPercent = percent;
}

uint32_t askUpdate() {
  if (confirmOpen()) return 0;  // es laeuft schon eine Frage: nicht verlaengern
  confirmAskedSet = true;
  confirmAsked = millis();
  confirmAnswer = 0;
  do confirmToken = esp_random(); while (!confirmToken);
  Serial.println("Firmware-Update angefragt: zum Erlauben innerhalb von 60 s kurz die BOOT-Taste druecken");
  return confirmToken;
}
bool confirming() { return confirmOpen(); }
void answerUpdate(bool yes) {
  if (!confirmOpen()) return;
  confirmAnswer = yes ? 1 : -1;
  confirmAnswered = millis();
  Serial.println(yes ? "Update erlaubt" : "Update abgelehnt");
}
int8_t updateAnswer(uint32_t token) {
  confirmTick();
  if (!confirmAskedSet || !token || token != confirmToken) return -1;
  return confirmAnswer;
}
void clearUpdateAnswer() {
  confirmAskedSet = false;
  confirmAnswer = 0;
}

}  // namespace status
