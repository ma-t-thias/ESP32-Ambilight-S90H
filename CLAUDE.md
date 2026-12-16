# CLAUDE.md – Regeln für KI-Sitzungen in diesem Repo

DIY-Ambilight von Matthias Steis für den Samsung S90H 65": HDMI-Splitter → USB-Grabber → Raspberry Pi Zero 2 W mit HyperHDR → WLAN → **ESP32-C6-DevKitC-1-N8** → 240 × WS2812B. Halter und Gehäuse in SolidCraft, Druck auf Anycubic Kobra S1. Ausführliche Doku: `README.md`, `docs/`.

Firmware und Weboberfläche stammen aus dem Schwesterprojekt `ma-t-thias/ESP32-LED-Kopfhoererstaender`. Verbesserungen dort lassen sich oft übernehmen: Module `net`, `effects`, `realtime`, `settings`, `wled_api`, `matter_dev`, `web/index.html` sind nah am Original.

## Zusammenarbeit
- **Sprache:** Deutsch, in kurzen, verständlichen Sätzen. Matthias ist Git-Einsteiger.
- **Wie ein Senior-Entwickler mit Team:** Jede nennenswerte Änderung vor dem PR von einem zweiten Agenten prüfen lassen und die Befunde beheben. Im PR-Text nennen, was die Prüfung fand.
- **Keep it simple:** nur das Nötige, keine Extra-Features ohne Nachfrage.
- **Doku im selben PR:** README und `docs/` mitziehen. Im PR-Text einen eigenen Abschnitt „Doku-Änderungen“.
- **PRs immer als Entwurf.** Bei jedem PR einen kurzen Git-Tipp für den nächsten Klick geben (Entwurf → „Ready for review“ → „Merge pull request“ → in Fork auf main „Pull“).
- **Weboberfläche** nach den Apple Human Interface Guidelines (wie beim Ständer).

## Harte Regeln
- Nie committen: `include/secrets.h`, `test_ota.ini`, `include/fw_version.h`, `update/`, `*.bin`.
- Keine Tags pushen, keine Branches löschen, kein Force-Push ohne ausdrückliches OK von Matthias.
- Update-Dateien (`update/Ambilight_C6DK_<Tag>.bin`) nur aus getaggten, sauberen Ständen.
- Auf Matthias' PC: Hauptordner `K:\Fork-GitHub\ESP32-Ambilight-S90H` bleibt auf `main`, nichts löschen/stashen ohne OK, flashen nur auf „flashen“, Push nur mit Freigabe.
- Teile bestellt Matthias selbst. Preise als ungeprüft kennzeichnen.

## Aufbau
| Pfad | Inhalt |
|---|---|
| `src/`, `include/config.h` | Firmware. Pins, LED-Zahlen je Seite und Stromgrenze in `config.h` |
| `src/status.*` | Ersatz fürs Display: serieller Monitor, Status-LED (GPIO8), Update-Bestätigung per BOOT-Taste |
| `web/index.html` | Weboberfläche → `python tools/web2h.py` erzeugt `src/webui_index.h` (beide committen) |
| `docs/` | Konzept, Stückliste, Verdrahtung, LED-Layout, HyperHDR, Mechanik |
| `cad/` | Druckteile als SolidCraft-Befehlsskript (JSON). SolidCraft speichert nur in Temp-Ordner, darum Skripte im Repo; STL per `solidcraft-cli run … --out` |

## Bauen
- `pio run -e esp32-c6-devkit`.
- In der Cloud ist die PlatformIO-Registry gesperrt: in einer Testkopie Bibliotheken als GitHub-URL und Toolchain über `platform_packages` (GitHub-Releases von Espressif) einbinden; `platformio.ini` im Repo nicht ändern.

## Hardware-Kurzfakten
- LED-Daten GPIO2 → 74AHCT125 → 330 Ω → DIN. Status-LED GPIO8 (WS2812 auf dem Board). BOOT GPIO9.
- 240 LEDs: links 42, oben 78, rechts 42, unten 78. Start von vorne gesehen unten links, im Uhrzeigersinn.
- 5 V / 10 A Tischnetzteil, Sicherung 10 A, drei Einspeisungen, Stromgrenze ab Werk 6500 mA (max. 7500).
- ESP-5V nur über Schottky 1N5819. Pi Zero 2 W über GPIO-Leiste Pin 2/6.
- Partitionen wie beim Ständer: otadata 0xE000, fctry 0x9000, nvs 0x3D0000 nicht verschieben.

## Mechanik (SolidCraft, nur auf Matthias' PC)
- PETG, einfarbig, gerundete Formen, keine Stützen, max. 240 mm je Teil.
- Am TV nur 3M VHB oder VESA-Gewinde, nie bohren. Teile untereinander stecken/clipsen.
- Jede Änderung danach in SolidCraft anzeigen.

## Lizenz
CC BY-NC-SA 4.0, „(C) 2026 Matthias Steis“ (siehe `LICENSE.md`).
