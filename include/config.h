// (C) 2026 Matthias Steis - CC BY-NC-SA 4.0 (Nachbau erlaubt, kommerzielle Nutzung nur mit Erlaubnis), siehe LICENSE.md
#pragma once
// Zentrale Einstellungen der Firmware. Hier wird alles angepasst, was von der
// Hardware abhaengt. WLAN-Zugangsdaten stehen NICHT hier: die gibt man beim
// ersten Start im Einrichtungs-WLAN ein (siehe README).

// Board: Espressif ESP32-C6-DevKitC-1-N8 (8 MB Flash). Es sitzt im Elektronikgehaeuse
// hinten am Fernseher, deshalb ohne Display. Bedient wird ueber die Weboberflaeche.

// Kennung des Boards im Namen der Update-Datei (tools/update_file.py), z. B.
// "Ambilight_C6DK_V1.0.0.bin". Das Web-Update nimmt nur passende Dateien an.
#define BOARD_TAG "C6DK"

// ---------------- LED-Streifen ----------------
#define LED_PIN 2            // GPIO2 (Leiste J1) -> 74AHCT125 Pin 2 (1A) -> 330 Ohm -> DIN; kein Strapping-Pin
#define LED_COLOR_ORDER GRB  // WS2812B ist fast immer GRB

// LEDs je Seite, von vorne auf den Fernseher gesehen. Passend zu den Haltern fuer den
// Samsung S90H 65" (WS2812B, 60 LEDs/m, Abstand 16,67 mm). Siehe docs/hardware/led-layout.md.
// Der Streifen beginnt unten links (von vorne gesehen) und laeuft im Uhrzeigersinn:
// links hoch, oben nach rechts, rechts runter, unten nach links zurueck.
#define LEDS_LEFT 42
#define LEDS_TOP 78
#define LEDS_RIGHT 42
#define LEDS_BOTTOM 78
#define LED_COUNT (LEDS_LEFT + LEDS_TOP + LEDS_RIGHT + LEDS_BOTTOM)  // 240

// Strombegrenzung fuer den Streifen in mA (WLED nennt das "ABL").
// Faustregel: ca. 85 % des Netzteil-Nennstroms, abzueglich ca. 1 A fuer Pi Zero 2 W, Grabber und ESP.
//   5 V / 10 A-Netzteil -> hoechstens 7500, ab Werk mit Reserve 6500.
// FastLED rechnet fuer Vollweiss mit ca. 47 mA je LED (240 LEDs = ca. 11 A). Am fertigen Aufbau
// mit dem Effekt "Hintergrundlicht" bei 100 % nachmessen.
// Bei Bildsync ist der Streifen im Mittel nur zu 20-40 % ausgesteuert; die Grenze greift
// vor allem bei hellen weissen Szenen und beim Effekt "Hintergrundlicht".
// Ueber die Weboberflaeche laesst sich der Wert spaeter anpassen; dies ist der Startwert.
#define LED_MAX_MILLIAMPS_DEFAULT 6500
#define LED_MAX_MILLIAMPS_LIMIT 7500  // Obergrenze, die die Weboberflaeche zulaesst (10-A-Netzteil)

// ---------------- Uhrzeit (Nachtmodus) ----------------
// Zeitzone als POSIX-Text: Deutschland mit Sommerzeit. Die Uhrzeit kommt per NTP aus dem Internet.
#define TIMEZONE "CET-1CEST,M3.5.0,M10.5.0/3"
#define NTP_SERVER1 "pool.ntp.org"
#define NTP_SERVER2 "time.cloudflare.com"

// ---------------- Bildsync (HyperHDR, Hyperion, PC-Programme) ----------------
// Kommen laenger als diese Zeit keine Bilddaten, laufen wieder die eigenen Effekte.
#define REALTIME_TIMEOUT_MS 2500
// E1.31/sACN: erstes Universum (ein Universum fasst 170 LEDs, 240 LEDs brauchen zwei).
#define REALTIME_E131_UNIVERSE 1
// Geraetename, unter dem HyperHDR, Home Assistant & Co. den Controller anzeigen
#define DEVICE_NAME "Ambilight"

// ---------------- Taster ----------------
// BOOT-Taster auf dem Board, durch das Loch im Gehaeusedeckel erreichbar.
// Kurz druecken: naechster Effekt bzw. Firmware-Update erlauben.
// 5 s halten: gespeicherte WLAN-Daten loeschen und Einrichtungs-WLAN starten.
// 10 s halten: Werkseinstellungen.
#define BUTTON_PIN 9

// ---------------- Status-LED ----------------
// RGB-LED (WS2812) auf dem DevKitC-1 an GPIO8. Zeigt WLAN-Einrichtung, Update-Rueckfrage und
// Fehler, weil es kein Display gibt. Siehe README, Abschnitt "Status-LED".
#define STATUS_LED_PIN 8

// ---------------- Netzwerk ----------------
#define HOSTNAME "ambilight"               // erreichbar als http://ambilight.local
#define SETUP_AP_SSID "Ambilight-Setup"    // offenes WLAN fuer die Ersteinrichtung
#define WIFI_CONNECT_TIMEOUT_MS 20000

// OTA-Update ueber WLAN (PlatformIO: upload_protocol = espota).
// Leer lassen = OTA aus. Eigenes Passwort am besten in include/secrets.h
// definieren (die Datei ist in .gitignore), z. B.:
//   #define OTA_PASSWORD "meinPasswort"
#if __has_include("secrets.h")
#include "secrets.h"
#endif
#ifndef OTA_PASSWORD
#define OTA_PASSWORD ""
#endif

#define COPYRIGHT_TEXT "(C) 2026 Matthias Steis"
