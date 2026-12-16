# Raspberry Pi Zero 2 W mit HyperHDR einrichten

HyperHDR liest das Bild vom USB-Grabber, rechnet die Randfarben (auch HDR → SDR) und schickt sie per WLAN an das ESP32.

## 1. Raspberry Pi OS schreiben

1. **Raspberry Pi Imager** am PC starten.
2. Gerät: *Raspberry Pi Zero 2 W*. System: **Raspberry Pi OS Lite (64-bit)**. Speicher: die microSD-Karte.
3. Bei „Einstellungen anpassen“: Hostname `hyperhdr`, Benutzer `pi` mit eigenem Passwort, WLAN (2,4 GHz, Land DE), SSH einschalten.
4. Schreiben, Karte in den Zero, Strom anschließen. Nach ca. 2 Minuten ist er unter `hyperhdr.local` erreichbar.

Alternativ gibt es fertige HyperHDR-SD-Images auf der [Release-Seite von HyperHDR](https://github.com/awawa-dev/HyperHDR/releases).

## 2. HyperHDR installieren

Per SSH anmelden (`ssh pi@hyperhdr.local`, unter Windows in der Eingabeaufforderung), dann die Befehle von der [HyperHDR-Installationsseite](https://awawa-dev.github.io):

```
type -p curl >/dev/null || sudo apt install curl -y
curl -fsSL https://awawa-dev.github.io/hyperhdr.public.apt.gpg.key | sudo dd of=/usr/share/keyrings/hyperhdr.public.apt.gpg.key \
&& sudo chmod go+r /usr/share/keyrings/hyperhdr.public.apt.gpg.key \
&& echo "deb [arch=$(dpkg --print-architecture) signed-by=/usr/share/keyrings/hyperhdr.public.apt.gpg.key] https://awawa-dev.github.io $(lsb_release -cs) main" | sudo tee /etc/apt/sources.list.d/hyperhdr.list > /dev/null \
&& sudo apt update \
&& sudo apt install hyperhdr -y
sudo systemctl enable --now hyperhdr@pi
```

Danach im Browser **http://hyperhdr.local:8090** öffnen.

## 3. Grabber einstellen

In HyperHDR unter **Video capturing**:

- Gerät: der USB-Grabber (MS2130, heißt oft „USB3 Video“).
- **Format YUYV**, Auflösung **640 × 480** oder **720 × 480**, **50 oder 60 fps**. MJPEG vermeiden, das belastet den Zero.
- **HDR-Tonemapping** einschalten, wenn der Splitter HDR an den Grabber durchreicht (Bild wirkt sonst blass).
- Schwarze Balken: „Smart black border detection“ einschalten, dann leuchten bei Kinofilmen die Ränder trotzdem passend.

## 4. LED-Gerät (das ESP32) eintragen

Unter **LED hardware → LED controller**:

- Typ **WLED**, Adresse `ambilight.local` (oder die IP aus der Weboberfläche, Info).
- Die LED-Zahl ergibt sich aus dem Layout unten (78 + 78 + 42 + 42 = 240).
- Achtung, noch zu testen: Der WLED-Treiber von HyperHDR kann beim Start und Stopp Ein/Aus und Helligkeit des Ambilights setzen. Stört das (z. B. Helligkeit springt auf 100 % oder das Ambilight bleibt danach aus), stattdessen Typ **E1.31 (udpe131)** an `ambilight.local` verwenden: Unicast, Universum 1, 170 LEDs je Universum. Das ändert nichts an den Einstellungen des Ambilights.
- In der Weboberfläche des Ambilights unter **Einstellungen → Bildsync** muss „Bilddaten annehmen“ an sein (ab Werk an).

Unter **LED hardware → LED layout** (Klassisch):

| Feld | Wert |
|---|---|
| Top | 78 |
| Bottom | 78 |
| Left | 42 |
| Right | 42 |
| Input position (Startversatz) | so wählen, dass LED 0 unten links liegt |
| Reverse direction | an oder aus, je nach Vorschau |

Der Streifen beginnt von vorne gesehen **unten links** und läuft **im Uhrzeigersinn** (links hoch, oben nach rechts …). In der Layout-Vorschau von HyperHDR leuchtet die erste LED hervorgehoben: Sie muss unten links sitzen, die zweite darüber. Zum Vergleich zeigt der Selbsttest des Ambilights die Seiten in Farben (siehe [hardware/led-layout.md](hardware/led-layout.md)).

Tipp: Mit einem Testbild (z. B. links rot, rechts blau) am Zuspieler prüfen, ob die Farben auf der richtigen Seite ankommen.

## 5. Feinschliff

- **Glättung (Smoothing):** 100–150 ms wirken ruhig, kürzer wirkt nervös.
- **Helligkeit/Farbe:** in HyperHDR unter *Image processing* den Weißabgleich an die Wandfarbe anpassen.
- **Ausschalten:** Kommen 2,5 s lang keine Daten, zeigt das Ambilight wieder seinen Effekt. Ob HyperHDR bei „kein Signal“ nichts oder Schwarz schickt, hängt von der Einstellung *Signal detection* ab; das am Gerät testen und hier nachtragen. Wer abends mit ausgeschaltetem TV kein Licht will, schaltet das Ambilight per Weboberfläche, Apple Home oder Home Assistant aus.
