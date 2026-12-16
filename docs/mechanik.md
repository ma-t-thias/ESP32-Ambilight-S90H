# Mechanik: Halter, Ecken, Gehäuse

> **Stand:** Alle Druckteile sind als parametrische Entwürfe fertig (Ordner `cad/`). Die Maße werden angepasst, sobald die Rückseite des S90H nachgemessen ist (siehe „Maße vom Fernseher“ unten).

## Gesamtübersicht

So sitzen die Teile auf der Rückseite (Ansicht von hinten, der LED-Anfang liegt hier unten rechts). Schwarz: LED-Profile, orange: Eckstücke, blau: Gehäuse, grün: Kabelclips. Die Lage des Gehäuses ist vorläufig.

![Gesamtübersicht von hinten](bilder/uebersicht_von_hinten.png)

![Gesamtübersicht schräg](bilder/uebersicht_schraeg.png)

## CAD-Dateien

Die Teile liegen als SolidCraft-Befehlsskript (JSON) im Ordner `cad/`. So lassen sie sich mit Git vergleichen und mit anderen Maßen neu erzeugen.

| Datei | Teil | Wichtige Parameter |
|---|---|---|
| `cad/led_profil.json` | LED-Profil gerade | `L` Länge (oben/unten 216,667 mm, links/rechts 175 mm), `tongue` Einstecktiefe Stift, `gap` Spiel |
| `cad/eckstueck.json` | Eckstück | `A` Armlänge ab Kreuzung der Fußmitten (27,15 mm), `tief` Beginn der tieferen Kabelrinne |
| `cad/steckstift.json` | Steckstift 3 × 3 × 16 mm | `tongue`, `stift` |
| `cad/kabelclip.json` | Kabelclip | – |
| `cad/uebersicht.json` | Gesamtübersicht: alle Teile auf der TV-Rückseite, Ansicht von hinten (der LED-Anfang liegt hier unten rechts). Nur zum Anschauen, nicht zum Drucken. | – |
| `cad/gehaeuse.json` | Elektronikgehäuse (Unterteil und Deckel) | `dc_d` Bohrung Hohlbuchse, `boot_x`/`boot_y` und `led_x`/`led_y` Lage von BOOT-Taste und Status-LED, `boot_z` Höhe der BOOT-Taste über dem Innenboden, `insert_d` Loch für Einschmelzmutter |

STL erzeugen geht in der SolidCraft-App (Skript ausführen, Parameter ändern, als STL exportieren) oder mit der SolidCraft-Kommandozeile `solidcraft-cli`, z. B. für die Seitenprofile:

```
solidcraft-cli run cad/led_profil.json --param L=175 --out led_profil_175.stl
```

Hinweise: `L` muss mindestens 100 mm sein (die Rundungen werden bei x = 100 mm gewählt). `tief` im Eckstück nicht unter 9 mm stellen, sonst wird die Wand zur Stifttasche zu dünn. Das Eckstück hat keine Rundungen, an der Stoßstelle zum Profil bleibt eine kleine, rein optische Kante.

Druckrichtung: Profile, Ecken und Gehäuse-Unterteil liegen auf dem Boden (z = 0 bzw. Gehäuseboden). Den Gehäusedeckel im Slicer umdrehen, sodass die glatte Oberseite auf dem Bett liegt. Die Lage von BOOT-Taste und Status-LED hängt davon ab, wo der ESP32 auf der Lochrasterplatine sitzt: nach dem Bestücken nachmessen und `boot_x`, `boot_y`, `boot_z`, `led_x`, `led_y` anpassen (Nullpunkt: innere Ecke vorne links am Boden).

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
| **Elektronikgehäuse** Unterteil | 1 | außen 154 × 78 × 32 mm, Wand und Boden 2 mm. Dome 7 mm hoch, Ø 7 mm: vier für den Pi Zero 2 W (Lochbild 58 × 23 mm), vier für die Lochrasterplatine 70 × 50 mm (Lochbild 66 × 46 mm, nachmessen). Der Zero liegt mit der Buchsenkante vorne und der SD-Karte links. Öffnung vorne vor seiner Buchse „USB“ für den Grabber, Bohrung links für die Hohlbuchse, rechts vier Kabelschlitze (3 Einspeisungen, Daten). Lüftungsschlitze unten in der Rückwand und links. Zwei Säulen hinten für die Deckelschrauben. Hinter dem Zero Platz für die Wago-Klemmen, hinter der Platine für den Sicherungshalter. Ebener Boden für VHB. |
| **Elektronikgehäuse** Deckel | 1 | steckt mit einem umlaufenden Rand (0,3 mm Spiel) im Unterteil und wird mit 2 Schrauben M2,5 × 8 gehalten. Führungsrohr für die BOOT-Taste, Loch für die Status-LED, Lüftungsschlitze. Zum Flashen per USB den Deckel abnehmen. |
| **Stößel** | 1 | Ø 3 mm mit Bund, wird von innen in das Führungsrohr gesteckt und drückt die BOOT-Taste. Stehend drucken. |
| **Kabelclip** | ca. 12 | Fuß 20 × 20 mm für VHB, Tunnel für einen Kabelbinder 2,5 mm. Hält Einspeise-, Daten- und HDMI-Leitungen; je einer direkt neben jeder Einspeisung dient als Zugentlastung. |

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
5. Einschmelzmuttern mit dem Lötkolben in die Dome und Säulen setzen. Kühlkörper auf den Prozessor des Zero kleben. Pi Zero und Lochrasterplatine (Eckbohrungen auf 2,7 mm aufbohren) festschrauben. Leitungen innen hinter den Kabelschlitzen mit einem Kabelbinder sichern (Zugentlastung). Stößel einsetzen, Deckel aufschrauben. Gehäuse mit VHB an die Rückseite kleben, Einspeisungen und Daten anschließen, Selbsttest.
