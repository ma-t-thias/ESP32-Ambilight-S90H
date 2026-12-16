# Konzept

## Ziel

Ein Ambilight für den Samsung S90H 65" zum Selbstbauen: LEDs hinten am Fernseher, die den Bildrand an die Wand verlängern. Ohne Bild soll es als ruhiges Hintergrundlicht oder mit Effekten laufen. Alle Halter und Gehäuse lassen sich auf einem Anycubic Kobra S1 drucken.

## Fernseher

| Wert | 65" S90H |
|---|---|
| Breite × Höhe × Tiefe (ohne Fuß) | 1444,3 × 831,7 × 39,9 mm |
| Gewicht ohne Fuß | 21,2 kg |
| VESA | 300 × 200 mm |

Quelle: [Samsung S90H Retailer Spec Sheet 2026](https://images.samsung.com/is/content/samsung/assets/au/offer/tnc/S90H_2026_Retailer_Spec_Sheet_10032026.pdf). Die Form der Rückseite (dünner oberer Teil, dickerer Elektronikbuckel unten) steht dort nicht. Sie muss am Gerät nachgemessen werden, bevor die Halter final sind (siehe [mechanik.md](mechanik.md)).

## Woher kommt das Bild?

Entschieden (16.12.2026): **HDMI-Splitter + USB-Grabber + Raspberry Pi Zero 2 W mit HyperHDR.**

Samsung lässt Apps im Fernseher nicht abgreifen. Eine reine ESP32-Lösung kann kein HDMI einlesen. Der Pi ist deshalb nötig, der kleine Zero 2 W reicht aber aus.

| Weg | Vorteil | Nachteil |
|---|---|---|
| **HDMI-Grabber + Pi (gewählt)** | echtes DIY, sehr schnell, HDR-Tonemapping in HyperHDR | nur externe Zuspieler, nicht die Apps im TV |
| Hue Sync TV-App im Samsung | auch TV-Apps | braucht Hue Bridge und Hue-Lightstrip, kaum DIY |
| Kamera vor dem TV | erfasst alles | Kamera sichtbar, Farben ungenau |

Folge: Alles, was mit Ambilight laufen soll, kommt über einen externen Zuspieler (Apple TV, Fire TV, Konsole, PC) durch den Splitter. Mehrere Zuspieler brauchen einen HDMI-Switch vor dem Splitter.

### Splitter

Der Splitter gibt das Signal an Ausgang 1 unverändert an den Fernseher (4K, HDR, bis 120 Hz je nach Splitter) und an Ausgang 2 heruntergerechnet (1080p, möglichst SDR) an den Grabber. Wichtig beim Kauf:

- **Herunterrechnen (Downscaling) an Ausgang 2**, sonst sinkt der TV-Ausgang auf das, was der Grabber kann.
- Für Spiele mit 120 Hz und VRR ein HDMI-2.1-Splitter, sonst reicht HDMI 2.0 (4K60 HDR).
- Kopierschutz (HDCP): Manche Zuspieler geben an einen Splitter nur aus, wenn beide Ausgänge HDCP-fähig sind. Das vor dem Kauf in Rezensionen prüfen.

### Grabber und Pi Zero 2 W

- Grabber mit **MS2130**-Chip (USB-3-Stecker, läuft auch an USB 2.0). Am Zero liefert er im Format YUYV bei kleiner Auflösung (z. B. 640 × 480 oder 720 × 480) 50 bis 60 Bilder pro Sekunde. Mehr braucht ein Ambilight nicht.
- Der Zero 2 W hat nur **einen** Micro-USB-Datenanschluss (OTG). Dort steckt der Grabber über ein kurzes OTG-Kabel. Strom bekommt der Zero über die GPIO-Leiste aus dem gemeinsamen 5-V-Netzteil.
- MJPEG vermeiden: Das Entpacken belastet den Zero stark. YUYV ist leichter.
- HyperHDR schickt die Farben per WLAN (2,4 GHz) an das ESP32. Bei 240 LEDs sind das 720 Byte pro Bild, das ist für WLAN wenig. Zu beobachten: Der C6 hat nur einen Kern; bei viel WLAN-Verkehr können WS2812-Streifen am C6 vereinzelt flackern. Falls das auftritt, gibt es Abhilfen in FastLED (größere RMT-Puffer).

Quelle zur Grabber-Wahl: [HyperHDR-Bauanleitung](https://hyperhdr.blogspot.com/2020/11/hyperhdr-prepare-for-building-buying_12.html).

## LEDs

- **WS2812B, 5 V, 60 LEDs/m, 10 mm breit, IP30** (ohne Silikonschlauch, damit er in den Halter passt).
- 240 LEDs: links 42, oben 78, rechts 42, unten 78 (siehe [hardware/led-layout.md](hardware/led-layout.md)). Das sind 4,0 m, also eine 5-m-Rolle.
- 60/m ist für ein Ambilight der übliche Wert: genug Auflösung an der Wand, überschaubarer Strom.
- Warum nicht 12 V (WS2815)? Weniger Spannungsabfall, aber ESP und Pi brauchen dann einen extra Wandler. Mit drei Einspeisepunkten reicht 5 V gut.

## Controller

**Espressif ESP32-C6-DevKitC-1-N8** (8 MB Flash). Gleicher Chip wie beim Kopfhörerständer, damit die Firmware (Weboberfläche, WLED-Schnittstelle, Matter, Web-Update) fast unverändert weiterläuft. Ein Display braucht es hinter dem TV nicht. Das Board hat zwei USB-C-Buchsen, eine RGB-Status-LED und die BOOT-Taste.

Pegelwandler 74AHCT125 von 3,3 V auf 5 V für die Datenleitung, wie beim Ständer.

## Strom

- **5 V / 10 A Tischnetzteil** (geschlossen, mit Hohlstecker). Kein offenes Schaltnetzteil hinter dem TV.
- Strombegrenzung in der Firmware ab Werk 6500 mA, höchstens 7500 mA. Vollweiß auf 240 LEDs bräuchte je nach Streifen 11 bis 14 A; beim Bildsync liegt der Mittelwert weit darunter. Am fertigen Aufbau nachmessen.
- Pi Zero 2 W mit Grabber braucht ca. 0,5 bis 0,8 A, das ESP32 ca. 0,2 A. Das ist in der Faustregel (85 % des Netzteilstroms minus Verbraucher) enthalten.
- Einspeisung an drei Stellen und eine Sicherung: siehe [hardware/verdrahtung.md](hardware/verdrahtung.md).

## Mechanik

- **LED-Halter:** gedruckte Profilstücke, die den Streifen um 45° nach außen kippen, damit das Licht zur Wand und nicht nach hinten geht. Befestigt mit doppelseitigem Klebeband (3M VHB), weil es auf der Rückseite keine Schraubpunkte gibt. Stücke höchstens 240 mm lang (Druckbett 250 mm), gesteckt mit Schwalbenschwanz.
- **Eckstücke** decken die Lötbrücken an den Ecken ab.
- **Elektronikgehäuse** für ESP32, Pi Zero 2 W, Pegelwandler, Sicherung und Anschlüsse. Befestigung über die VESA-Gewinde (wenn frei) oder Klebeband. Loch für die BOOT-Taste und ein Lichtleiter für die Status-LED.
- **Kabelclips** für Einspeise- und Datenleitungen.
- CAD in SolidCraft, wie beim Kopfhörerständer. Gerundete Formen, einfarbig druckbar, PETG wegen der Wärme hinter dem TV.

## Offene Punkte

1. Rückseite des S90H nachmessen: Wo endet der dünne Teil, wie dick ist er, wo sitzt der Fuß bzw. die Wandhalterung?
2. Steht der TV auf dem Fuß oder hängt er an der Wand? Davon hängen Unterkante (Fuß) und Gehäusebefestigung (VESA) ab.
3. Splitter- und Grabbermodell auswählen (Matthias bestellt selbst).
4. Verhalten mit HyperHDR am echten Gerät testen: Was schickt HyperHDR bei „kein Signal“ (Schwarz oder nichts), und ändert der WLED-Treiber beim Start/Stopp Ein/Aus oder Helligkeit? Siehe [hyperhdr.md](hyperhdr.md).
