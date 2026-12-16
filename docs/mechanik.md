# Mechanik: Halter, Ecken, Gehäuse

> **Stand:** LED-Profil, Eckstück und Steckstift sind als parametrische Entwürfe fertig (Ordner `cad/`). Gehäuse, Einspeise-Clip und Kabelclips folgen. Die Maße werden angepasst, sobald die Rückseite des S90H nachgemessen ist (siehe „Maße vom Fernseher“ unten).

## CAD-Dateien

Die Teile liegen als SolidCraft-Befehlsskript (JSON) im Ordner `cad/`. So lassen sie sich mit Git vergleichen und mit anderen Maßen neu erzeugen.

| Datei | Teil | Wichtige Parameter |
|---|---|---|
| `cad/led_profil.json` | LED-Profil gerade | `L` Länge (oben/unten 216,667 mm, links/rechts 175 mm), `tongue` Einstecktiefe Stift, `gap` Spiel |
| `cad/eckstueck.json` | Eckstück | `A` Armlänge ab Kreuzung der Fußmitten (27,15 mm), `tief` Beginn der tieferen Kabelrinne |
| `cad/steckstift.json` | Steckstift 3 × 3 × 16 mm | `tongue`, `stift` |

STL erzeugen geht in der SolidCraft-App (Skript ausführen, Parameter ändern, als STL exportieren) oder mit der SolidCraft-Kommandozeile `solidcraft-cli`, z. B. für die Seitenprofile:

```
solidcraft-cli run cad/led_profil.json --param L=175 --out led_profil_175.stl
```

Hinweise: `L` muss mindestens 100 mm sein (die Rundungen werden bei x = 100 mm gewählt). `tief` im Eckstück nicht unter 9 mm stellen, sonst wird die Wand zur Stifttasche zu dünn. Das Eckstück hat keine Rundungen, an der Stoßstelle zum Profil bleibt eine kleine, rein optische Kante.

## Vorgaben

- Drucker **Anycubic Kobra S1**, Bauraum 250 × 250 × 250 mm. Kein Teil länger als 240 mm.
- **PETG**, einfarbig schwarz. PLA kann hinter dem warmen Panel weich werden.
- Gerundete Formen, keine Stützen nötig, Wandstärke mindestens 1,6 mm (4 Linien à 0,4 mm).
- Teile untereinander stecken oder clipsen. An den Fernseher selbst nur mit **3M VHB** (keine Bohrungen am TV).

## Teile

| Teil | Anzahl | Beschreibung |
|---|---|---|
| **LED-Profil gerade** | 20 | Rinne 10,4 mm für den Streifen, um 45° nach außen gekippt; Fußfläche 20 mm breit für 19-mm-VHB; an beiden Enden eine Tasche für den Steckstift; oben/unten je 6 × 216,7 mm, links/rechts je 4 × 175 mm |
| **Steckstift** | 24 | 3 × 3 × 16 mm, verbindet Profile und Eckstücke (Taschen mit 0,2 mm Spiel) |
| **Eckstück** | 4 | gleiche Form für alle vier Ecken; Gehrung 45°, Arme je 27,15 mm ab Kreuzung der Fußmitten; Rinne zur Ecke hin 1 mm tiefer für die Lötbrücke |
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
2. Profile je Seite mit Steckstiften zusammenstecken, Eckstücke ebenso anstecken. Streifen einkleben (Eigenkleber des Streifens).
3. Ecken verlöten, die Lötbrücke in die tiefere Rinne des Eckstücks legen.
4. Rückseite mit Isopropanol reinigen, Profile mit VHB aufkleben, 30 s fest andrücken. VHB erreicht nach 24 h die volle Festigkeit, erst dann Kabel belasten.
5. Gehäuse montieren, Einspeisungen und Daten anschließen, Selbsttest.
