# ESP32-Ambilight-S90H

DIY-Ambilight für den Samsung **S90H 65"** (OLED, 2026). 240 LEDs hinten am Fernseher leuchten in den Farben am Bildrand. Ein HDMI-Splitter zweigt das Bild ab, ein USB-Grabber am **Raspberry Pi Zero 2 W** liest es ein, **HyperHDR** rechnet daraus die Farben, und ein **ESP32-C6** treibt die LEDs. Ohne Bild laufen eigene Effekte, ab Werk ein ruhiges Hintergrundlicht in 6500 K.

Halter für den LED-Streifen und das Gehäuse für die Elektronik sind zum Selbstdrucken (Anycubic Kobra S1, Konstruktion in SolidCraft).

> **Stand:** Firmware und Konzept stehen. LED-Profil, Eckstück, Steckstift und Elektronikgehäuse sind entworfen (Ordner `cad/`), Einspeise-Clip und Kabelclips folgen (siehe [docs/mechanik.md](docs/mechanik.md)).

## So funktioniert es

```
Zuspieler (Apple TV, Konsole …)
        │ HDMI
        ▼
 HDMI-Splitter ──── Ausgang 1 (4K/HDR unverändert) ───▶ Samsung S90H
        │ Ausgang 2 (heruntergerechnet, 1080p SDR)
        ▼
 USB-Grabber (MS2130) ── USB-OTG ──▶ Raspberry Pi Zero 2 W (HyperHDR)
                                              │ WLAN, DDP / WLED-UDP
                                              ▼
 5-V-Netzteil 10 A ─────────────────────▶ ESP32-C6 ── 74AHCT125 ──▶ 240 × WS2812B
```

Wichtig: Nur Bild über HDMI wird erfasst. Apps, die direkt im Fernseher laufen (Netflix-App des TV usw.), sieht der Grabber nicht. Samsung bietet dafür keine Schnittstelle. Darum am besten alles über einen externen Zuspieler schauen. Mehr dazu in [docs/konzept.md](docs/konzept.md).

## Dokumentation

| Datei | Inhalt |
|---|---|
| [docs/konzept.md](docs/konzept.md) | Aufbau, Entscheidungen, Grenzen |
| [docs/stueckliste.md](docs/stueckliste.md) | Was man kaufen muss |
| [docs/hardware/verdrahtung.md](docs/hardware/verdrahtung.md) | Schaltung, Einspeisung, Absicherung |
| [docs/hardware/led-layout.md](docs/hardware/led-layout.md) | LEDs je Seite, Anfang, Laufrichtung |
| [docs/hyperhdr.md](docs/hyperhdr.md) | Pi Zero 2 W und HyperHDR einrichten |
| [docs/mechanik.md](docs/mechanik.md) | Halter, Gehäuse, Druck und Montage |
| `cad/` | SolidCraft-Befehlsskripte der Druckteile (parametrisch) |

## Firmware bauen und flashen

Voraussetzung: VS Code mit PlatformIO.

1. Repo mit Fork klonen, z. B. nach `K:\Fork-GitHub\ESP32-Ambilight-S90H`.
2. Den Ordner in VS Code öffnen. PlatformIO lädt beim ersten Bauen die Plattform `pioarduino` (Arduino-Core 3 für den ESP32-C6) und die Bibliotheken FastLED und ArduinoJson.
3. ESP32-C6-DevKitC-1 per USB-C anschließen (Buchse **USB**, nicht UART), **Upload** klicken.
4. Serieller Monitor mit 115200 Baud zeigt Verbindung, IP-Adresse und das Gerätepasswort.

Es gibt eine Umgebung: `esp32-c6-devkit`. Die Partitionstabelle (`partitions_8mb.csv`) wird nur per USB geschrieben. Die Versionskennung kommt wie beim Kopfhörerständer aus Git (`tools/version.py`), Update-Dateien für das Web-Update nur aus getaggten Ständen (`tools/update_file.py`, Name `Ambilight_C6DK_<Tag>.bin`).

## Erste Einrichtung

1. Beim ersten Start öffnet der Controller das WLAN **`Ambilight-Setup`** (ohne Passwort). Die Status-LED auf dem Board atmet blau.
2. Mit dem Handy verbinden. Die Einrichtungsseite öffnet sich meist von selbst, sonst `http://192.168.4.1`.
3. Heim-WLAN wählen (2,4 GHz), Passwort eingeben, **Speichern und verbinden**. Die Seite zeigt jetzt das **Gerätepasswort** für die Weboberfläche: bitte notieren.
4. Danach erreichst du die Steuerung unter **http://ambilight.local**.

Gerätepasswort vergessen? USB anschließen, im seriellen Monitor `info` eingeben. Es steht auch beim Start im Monitor.

## Bedienung

Die Weboberfläche ist dieselbe wie beim Kopfhörerständer: Ein/Aus, Helligkeit, Presets, 25 Effekte mit Vorschau, Farben, Paletten, Nachtmodus, Apple Home über Matter, Home Assistant und WLED-App, Firmware-Update, Selbsttest. Neu sind:

- **Hintergrundlicht** (letzter Effekt, Nr. 24 in der API, ab Werk aktiv): gleichmäßiges Weiß, „Intensität“ stellt die Farbtemperatur von 2700 K bis 6500 K ein. 6500 K ist der Normwert für Licht hinter einem Fernseher.
- **Bildsync** (Einstellungen): Bilddaten von HyperHDR annehmen. Kommen 2,5 s lang keine Daten, läuft wieder der gewählte Effekt (wie sich HyperHDR bei „kein Signal“ verhält, ist noch am Gerät zu testen, siehe [docs/hyperhdr.md](docs/hyperhdr.md)). Der Nachtmodus dimmt nur Effekte, nicht den Bildsync.
- **BOOT-Taste** am Gehäuse: kurz = einschalten bzw. nächster Effekt, 5 s = WLAN neu einrichten, 10 s = Werkseinstellungen. Bei einem Firmware-Update aus dem Browser bestätigt ein kurzer Druck das Update (Status-LED blinkt gelb).

### Status-LED

Es gibt kein Display. Die RGB-LED auf dem DevKitC-1 zeigt:

| Farbe | Bedeutung |
|---|---|
| kurz grün | Firmware startet |
| blau atmend | Einrichtungs-WLAN aktiv |
| gelb blinkend | Firmware-Update wartet auf die BOOT-Taste (60 s) |
| lila | Update läuft |
| rot | Meldung vor einem Neustart oder Fehler |
| aus | normaler Betrieb |

### Selbsttest

In der Weboberfläche unter **Einstellungen → Wartung → Selbsttest** oder per USB mit `selftest`. Die LEDs leuchten rot, grün, blau und weiß (gleich hell bis zum Ende heißt: Einspeisung in Ordnung), ein Lichtpunkt läuft einmal rundherum, dann leuchten die Seiten in eigenen Farben: links rot, oben grün, rechts blau, unten gelb, jeweils mit einer weißen ersten LED. So prüft man Anfang und Laufrichtung für HyperHDR. Zum Schluss die BOOT-Taste drücken.

## Schnittstellen

- **Bilddaten:** DDP (UDP 4048), WLED-UDP (21324, DRGB/DNRGB/WARLS), E1.31 (5568, Unicast; 240 LEDs brauchen 2 Universen) und Adalight über USB.
- **WLED-JSON:** `/json/info`, `/json/state` usw., damit HyperHDR, Home Assistant und die WLED-App das Ambilight als WLED-Gerät erkennen.
- **Eigene API:** `/api/state`, `/api/info` (mit `layout` = LEDs links, oben, rechts, unten), `/api/live`, `/api/selftest`. Änderungen brauchen das Gerätepasswort im Kopf `X-Key`.

## Herkunft

Firmware und Weboberfläche sind aus meinem Projekt [ESP32-LED-Kopfhoererstaender](https://github.com/ma-t-thias/ESP32-LED-Kopfhoererstaender) abgeleitet. Entfernt wurden Display, Touch, Lagesensor, Drucksensor, Mikrofon und ARGB-Eingang. Neu sind Status-LED, BOOT-Bestätigung für Updates, Seiten-Test und der Effekt Hintergrundlicht.

## Lizenz

© 2026 Matthias Steis, Lizenz [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/deed.de). Das gilt für Firmware, Weboberfläche, Doku und die CAD-Dateien in `cad/` samt daraus erzeugten STL-Dateien.

- **Nachbau erlaubt:** für dich selbst und andere nicht kommerzielle Zwecke, auch geändert.
- **Keine gewerbliche Nutzung** ohne schriftliche Erlaubnis von Matthias Steis (z. B. kein Verkauf von Bausätzen, Druckteilen oder fertigen Geräten).
- **Namensnennung** und Weitergabe nur unter derselben Lizenz.

Details in [LICENSE.md](LICENSE.md), fremde Bibliotheken in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
