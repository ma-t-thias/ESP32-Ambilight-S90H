# Verdrahtung

## Übersicht

```
 5-V-Netzteil 10 A ── Hohlbuchse 5,5/2,5 ── Sicherung 10 A (Flachsicherung) ──┬── Verteiler +5 V / GND (Wago 221)
                                                                              │
     ┌──────────────────────────┬───────────────────────────┬───────────────┼────────────────────┐
     │                          │                           │               │                    │
 Einspeisung 1             Einspeisung 2               Einspeisung 3    Pi Zero 2 W         ESP32-C6-DevKitC-1
 Anfang (unten links)      Ecke oben rechts            Ende (unten      GPIO-Leiste         5V-Pin über
 + 1000 µF                 1,5 mm²                     links, Ring zu)  Pin 2 = 5 V         Schottky 1N5819
 1,5 mm²                                               1,5 mm²          Pin 6 = GND         GND
                                                                             │ Micro-USB (OTG)
                                                                        USB-Grabber

 ESP32 GPIO2 ── 74AHCT125 (1A → 1Y) ── 330 Ω ── DIN des Streifens (Anfang, unten links)
```

## Stromlaufplan im Detail

| Von | Nach | Hinweis |
|---|---|---|
| Netzteil + | Sicherungshalter → Verteiler +5 V | Flachsicherung 10 A, Halter mit 1,5-mm²-Litze |
| Netzteil − | Verteiler GND | |
| Verteiler +5 V/GND | Streifen-Anfang (unten links) | 1,5 mm², dort Elko 1000 µF / 10 V zwischen +5 V und GND |
| Verteiler +5 V/GND | Ecke oben rechts | 1,5 mm², an die Lötbrücke zwischen oben und rechts |
| Verteiler +5 V/GND | Streifen-Ende (LED 239, unten links) | 1,5 mm², schließt den Ring. Nur +5 V und GND, **nicht** DOUT |
| Verteiler +5 V | ESP32 5V-Pin | über Schottky-Diode 1N5819 (Anode Verteiler, Kathode ESP), damit die USB-Buchse nicht zurückspeist |
| Verteiler GND | ESP32 GND | |
| Verteiler +5 V/GND | Pi Zero 2 W Pin 2 (5 V) und Pin 6 (GND) | 0,5 mm² reicht. Achtung: Die GPIO-Leiste hat keine Sicherung und keinen Verpolungsschutz. Vor dem Anstecken mit dem Multimeter prüfen. |
| ESP32 GPIO2 | 74AHCT125 Pin 2 (1A) | |
| 74AHCT125 Pin 3 (1Y) | 330 Ω → DIN Streifen | 330 Ω nah am Pegelwandler |
| 74AHCT125 Pin 1 (1OE) | GND | Kanal 1 immer an |
| 74AHCT125 Pin 14 / Pin 7 | +5 V / GND | 100 nF direkt an Pin 14 |
| 74AHCT125 Eingänge 2A, 3A, 4A (Pin 5, 9, 12) und OE 2–4 (Pin 4, 10, 13) | GND | unbenutzte Eingänge nicht offen lassen |

Der Grabber steckt über ein Micro-USB-OTG-Kabel (Micro-B-Stecker auf USB-A-Buchse) in der Buchse **USB** des Zero (die innere, nicht **PWR IN**).

## Warum drei Einspeisungen?

Ein dünner 5-V-Streifen verliert über die Länge Spannung. Ohne Einspeisung wird Weiß am Ende gelblich. Mit Strom am Anfang, oben rechts und am Ende muss jede Einspeisung höchstens ca. 80 LEDs in jede Richtung versorgen. Der Selbsttest zeigt es: Bei „alle LEDs weiß“ müssen alle Seiten gleich hell und gleich weiß sein.

## Sicherheit

- Nur ein **geschlossenes** Tischnetzteil mit CE-Zeichen verwenden. Keine offenen Schaltnetzteile mit 230-V-Klemmen hinter dem Fernseher.
- Sicherung direkt nach der Hohlbuchse, bevor sich die Leitungen verzweigen.
- Leitungen für die Einspeisung mindestens 1,5 mm² (bzw. AWG 16).
- Strombegrenzung in der Weboberfläche (Einstellungen → Stromgrenze): 85 % des Netzteilstroms minus ca. 1 A für Pi, Grabber und ESP. Bei 10 A also höchstens 7500 mA, ab Werk 6500 mA. Am fertigen Aufbau mit „Hintergrundlicht“ bei 100 % den Strom nachmessen.
- **Zum Flashen per USB das Netzteil abziehen.** Die 1N5819 schützt nur das Netzteil vor dem USB-Strom. Ob das DevKitC-1 selbst verhindert, dass das Netzteil über den 5V-Pin in den PC speist, ist noch nicht am Schaltplan geprüft. Bis dahin lieber ohne Netzteil flashen oder später per WLAN updaten.

## Steckverbindungen

- Streifen-Daten: JST-SM 3-polig (Daten + GND als Bezug), so lässt sich das Gehäuse abnehmen.
- Einspeisungen: JST-SM nimmt keine 1,5 mm² auf und ist nur für ca. 3 A gedacht. Strom deshalb über XT30-Stecker (bis 15 A) oder direkt in die Wago-Klemmen.
- Ecken: kurze Litzen (0,5 mm² für Daten, 1,0 mm² für +5 V/GND) zwischen den Streifenstücken angelötet, unter dem Eckstück.
- Im Gehäuse: Wago 221 als Verteiler, Lochrasterplatine 70 × 50 mm mit dem ESP32 (auf Buchsenleisten), Pegelwandler, Diode und Kondensatoren.
