# Mechanik: Halter, Ecken, Gehäuse

> **Stand:** Plan. Die Teile entstehen in SolidCraft, sobald die Rückseite des S90H nachgemessen ist (siehe „Maße vom Fernseher“ unten).

## Vorgaben

- Drucker **Anycubic Kobra S1**, Bauraum 250 × 250 × 250 mm. Kein Teil länger als 240 mm.
- **PETG**, einfarbig schwarz. PLA kann hinter dem warmen Panel weich werden.
- Gerundete Formen, keine Stützen nötig, Wandstärke mindestens 1,6 mm (4 Linien à 0,4 mm).
- Teile untereinander stecken oder clipsen. An den Fernseher selbst nur mit **3M VHB** (keine Bohrungen am TV).

## Teile

| Teil | Anzahl | Beschreibung |
|---|---|---|
| **LED-Profil gerade** | ca. 18 | Rinne 10,4 mm für den Streifen, um 45° nach außen gekippt; Fußfläche 20 mm breit für 19-mm-VHB; Enden mit Schwalbenschwanz zum Zusammenstecken; Länge je Seite gleichmäßig aufgeteilt (oben/unten 6 × ca. 217 mm, links/rechts 3 × ca. 233 mm) |
| **Eckstück** | 4 | verbindet zwei Profile im 90°-Winkel, Kanal für die Lötbrücke, abnehmbarer Deckel |
| **Einspeise-Clip** | 2 | Profil-Aufsatz mit Zugentlastung für 1,5-mm²-Leitungen (Anfang und Ecke oben rechts) |
| **Elektronikgehäuse** Unterteil | 1 | Platz für Pi Zero 2 W (65 × 30 mm), ESP32-C6-DevKitC-1 (ca. 52 × 25 mm), Lochrasterplatine, 4 × Wago 221, Sicherungshalter, Hohlbuchse; Lüftungsschlitze; Befestigung VESA oder VHB |
| **Elektronikgehäuse** Deckel | 1 | geclipst, Loch für BOOT-Taste mit Stößel, Lichtleiter für die Status-LED, Öffnungen für USB-C (ESP) und den Grabber |
| **Grabber-Halter** | 1 | Klemme für den USB-Grabber am Gehäuse |
| **Kabelclip** | ca. 10 | für Einspeise- und HDMI-Leitungen, VHB |

## Maße vom Fernseher (bitte nachmessen)

Für die finalen Halter fehlen Maße, die im Datenblatt nicht stehen:

1. Wie weit reicht der **dünne Teil** der Rückseite von der Kante nach innen (oben, links, rechts, unten)?
2. Wie dick ist der Fernseher dort, und ist die Fläche **eben**?
3. Wo sitzt der **Buckel** mit der Elektronik, und wie groß ist er?
4. Steht der TV auf dem **Fuß** oder hängt er an der **Wand**? Wo sitzt der Fuß hinten an der Unterkante?
5. Abstand der Rückseite zur Wand (für die Ausleuchtung).

## Montage (vorläufig)

1. Streifen auf 700 / 1300 / 700 / 1300 mm zuschneiden (an den Schnittmarken).
2. Profile je Seite zusammenstecken, Streifen einkleben (Eigenkleber des Streifens).
3. Ecken verlöten, Eckstücke aufsetzen.
4. Rückseite mit Isopropanol reinigen, Profile mit VHB aufkleben, 30 s fest andrücken. VHB erreicht nach 24 h die volle Festigkeit, erst dann Kabel belasten.
5. Gehäuse montieren, Einspeisungen und Daten anschließen, Selbsttest.
