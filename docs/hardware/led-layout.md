# LED-Anordnung

Von **vorne** auf den Fernseher gesehen. Der Streifen beginnt **unten links** und läuft **im Uhrzeigersinn**: links hoch, oben nach rechts, rechts runter, unten zurück nach links.

```
        oben: LED 42 … 119 (78 LEDs) ───────────────▶
   ┌──────────────────────────────────────────────────────┐
   ▲                                                      │
 links                                                 rechts
 LED 0 … 41                                       LED 120 … 161
 (42 LEDs)                                          (42 LEDs)
   │                                                      ▼
   └──────────────────────────────────────────────────────┘
   ◀────────── unten: LED 162 … 239 (78 LEDs)
   ▲ Start (Daten und Einspeisung 1)
```

Hinten auf den Fernseher gesehen ist es spiegelverkehrt: Der Anfang liegt dann **unten rechts**, und der Streifen läuft gegen den Uhrzeigersinn.

## Maße

| Seite | LEDs | Streifenlänge | Fernseher-Kante |
|---|---|---|---|
| links | 42 | 700 mm | 831,7 mm |
| oben | 78 | 1300 mm | 1444,3 mm |
| rechts | 42 | 700 mm | 831,7 mm |
| unten | 78 | 1300 mm | 1444,3 mm |
| **gesamt** | **240** | **4000 mm** | |

LED-Abstand 16,67 mm (60/m). Jede Seite ist ein eigenes Stück, an den Ecken mit kurzen Litzen verbunden (Lötbrücke unter dem Eckstück). Der Streifen sitzt ca. 45 mm von der Außenkante entfernt und endet je Seite ca. 25 mm vor der Ecke.

Steht der TV auf dem Fuß und stört dieser die Unterkante, kann die untere Seite in der Mitte eine Lücke bekommen. Dann die LED-Zahl unten in `include/config.h` (`LEDS_BOTTOM`) anpassen und die Lücke in HyperHDR eintragen.

## Einstellungen ändern

Die Zahlen stehen in `include/config.h` (`LEDS_LEFT`, `LEDS_TOP`, `LEDS_RIGHT`, `LEDS_BOTTOM`). Die Weboberfläche zeigt sie unter **Einstellungen → Bildsync**, `/api/info` liefert sie als `layout`.

## Prüfen

Der Selbsttest zeigt die Seiten in Farben (links rot, oben grün, rechts blau, unten gelb) und die erste LED jeder Seite weiß. Stimmt das von vorne gesehen, passt die Einstellung zu HyperHDR (siehe [../hyperhdr.md](../hyperhdr.md)).
