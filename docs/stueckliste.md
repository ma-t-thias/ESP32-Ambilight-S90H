# Stückliste

Matthias bestellt selbst. Preise sind **ungeprüfte Richtwerte** (Dezember 2026), nur zur Orientierung.

## Elektronik

| Anz. | Teil | Hinweis | ca. Preis (ungeprüft) |
|---|---|---|---|
| 1 | Espressif **ESP32-C6-DevKitC-1-N8** | 8 MB Flash nötig (Matter, Web-Update) | 10 € |
| 1 | **Raspberry Pi Zero 2 W** | mit Stiftleiste (Zero 2 WH) oder Leiste selbst einlöten | 18 € |
| 1 | microSD-Karte 16–32 GB | für Raspberry Pi OS Lite + HyperHDR | 6 € |
| 1 | **USB-HDMI-Grabber mit MS2130** | USB-3-Stick, läuft an USB 2.0 | 15–25 € |
| 1 | Micro-USB-OTG-Kabel (Micro-B auf USB-A-Buchse, kurz) | für den Grabber am Zero | 3 € |
| 1 | **HDMI-Splitter 1 → 2 mit Downscaling** | HDMI 2.1 für 4K120/VRR, sonst HDMI 2.0 (4K60 HDR); HDCP-Verhalten in Rezensionen prüfen | 30–80 € |
| 2 | HDMI-Kabel (passend zum Splitter) | eins Splitter → TV, eins Splitter → Grabber | 10 € |
| 1 | **WS2812B-Streifen 5 V, 60 LEDs/m, 5 m, IP30, 10 mm breit** | 4,0 m werden gebraucht | 20–30 € |
| 1 | **5-V-Netzteil 10 A** (geschlossenes Tischnetzteil, Hohlstecker 5,5/2,5) | CE, mindestens 50 W | 20–30 € |
| 1 | Einbau-Hohlbuchse 5,5/2,5 mm, Bohrung 11 mm | passend zum Netzteil; auf Nennstrom 10 A achten, passend zur Sicherung (viele Buchsen können nur 5 A) | 2 € |
| 1 | Flachsicherungshalter (inline) + Flachsicherung 10 A | | 3 € |
| 1 | 74AHCT125 (DIP-14) + IC-Fassung | Pegelwandler 3,3 V → 5 V | 2 € |
| 1 | Widerstand 330 Ω | Datenleitung | – |
| 1 | Schottky-Diode 1N5819 | vor dem 5V-Pin des ESP | – |
| 1 | Elko 1000 µF / 10 V | am Streifen-Anfang | 1 € |
| 1 | Kondensator 100 nF | am 74AHCT125 | – |
| 1 | Lochrasterplatine 70 × 50 mm (mit 4 Eckbohrungen) | trägt ESP32, Pegelwandler & Co. | 1 € |
| 2 | Buchsenleiste 1 × 16, Raster 2,54 mm | ESP32 steckbar auf der Lochrasterplatine | 1 € |
| 4 | Wago 221-415 (5-polig) | Verteiler +5 V / GND: am +5 V hängen 6 Leiter (Eingang, 3 Einspeisungen, ESP, Pi), also je 2 Klemmen gebrückt | 5 € |
| 1 | JST-SM-Stecker 3-polig (Paar) | Datenleitung abnehmbar | 1 € |
| 3 | XT30-Stecker (Paar) | Einspeisungen abnehmbar (JST-SM ist für 1,5 mm² zu klein) | 3 € |
| 5 m | Litze 1,5 mm² rot/schwarz | Einspeisung | 6 € |
| 2 m | Litze 0,5 mm² (3 Farben) | Daten, Ecken, Pi | 3 € |
| – | Dupont-Buchsen 2-polig | Strom für den Pi Zero | – |

## Mechanik

| Anz. | Teil | Hinweis |
|---|---|---|
| ca. 1 kg | PETG (schwarz) | Halter, Ecken, Gehäuse; PETG wegen der Wärme hinter dem OLED |
| 1 Rolle | 3M VHB 4910 oder 5952, 19 mm breit | Halter und Gehäuse an der TV-Rückseite |
| – | Isopropanol | Rückseite vor dem Kleben entfetten |
| 10 | Einschmelzmuttern M2,5 | Gehäuse |
| 8 | M2,5 × 6 Schrauben | Pi Zero 2 W und Lochrasterplatine |
| 2 | M2,5 × 8 Schrauben | Gehäusedeckel |
| 1 | Kühlkörper für den Pi Zero 2 W (selbstklebend) | HyperHDR läuft dauernd |
| 20 | Kabelbinder 2,5 mm breit | Kabelclips und Zugentlastung im Gehäuse |

## Druckteile (PETG)

| Anz. | Teil | Datei |
|---|---|---|
| 12 | LED-Profil 216,7 mm (oben und unten) | `cad/led_profil.json` |
| 8 | LED-Profil 175 mm (links und rechts) | `cad/led_profil.json` mit `L = 175` |
| 4 | Eckstück | `cad/eckstueck.json` |
| 24 | Steckstift 3 × 3 × 16 mm | `cad/steckstift.json` |
| 1 | Gehäuse-Unterteil, Deckel und Stößel | `cad/gehaeuse.json` |
| ca. 12 | Kabelclip | `cad/kabelclip.json` |

Details zu Maßen, Druck und Montage in [mechanik.md](mechanik.md).
