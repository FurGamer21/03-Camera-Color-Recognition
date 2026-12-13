# Kamera-Farberkennung mit ESP32

**Abgeschlossener Lernprototyp v0.1.0 - 13.12.2026.** Eine OV3660-Kamera
liefert ein Livebild an ein lokales PC-Fenster. Der ESP32 ordnet den zentralen
Bildbereich einer von 24 Farbgruppen zu. Regler beeinflussen Kamerabild und
Klassifikation. Das Projekt ist kein kalibriertes Farbmessgeraet.

## Projektmappe und Handout

- [Vollstaendige Projektmappe (PDF)](docs/portfolio/Furkan_Ceylan_Projektmappe_Kamera.pdf)
- [Einseitiges Bewerbungs-Handout (PDF)](docs/portfolio/Furkan_Ceylan_Handout_Kamera.pdf)
- [Versionierter Quellstand v0.1.0](https://github.com/FurGamer21/03-Camera-Color-Recognition/tree/v0.1.0)

![ESP32 auf Kameraerweiterung mit OV3660](hardware/photos/camera-assembly.jpg)

## Verhalten

- 320x240-JPEG mit zwei internen Bildpuffern, kein PSRAM vorausgesetzt.
- Lokale USB-UART-Verbindung, 921600 Baud, binaere JPEG-Nutzdaten.
- Gemessen etwa 6-7 angezeigte Bilder/s, abhaengig von Motiv und Einstellungen.
- 40x30 Pixel im Zentrum des dekodierten 80x60-Bildes stimmen ueber Farbnamen ab.
- Mindestens 60 Prozent Pixeluebereinstimmung und drei gleiche Kandidaten
  in Folge; andernfalls Anzeige Unbekannt. Prozentwert ist keine Genauigkeit.
- Ein Objekt soll den gruenen Pruefrahmen ausfuellen. Hintergrund und Muster
  koennen das Ergebnis uneindeutig machen.
- Kein LCD, WLAN oder Cloud erforderlich.

Palette: Schwarz, Dunkelgrau, Grau, Hellgrau, Weiss, Rot, Dunkelrot, Rosa,
Pink, Orange, Braun, Dunkelbraun, Beige, Gelb, Hellgelb, Gruen, Hellgruen,
Dunkelgruen, Oliv, Blau, Hellblau, Dunkelblau, Tuerkis und Violett.

## Grenzen

Die Erkennung funktioniert nur bedingt. Rot wurde in einem Lauf 25-mal in
Folge erkannt; ein blauer Testgegenstand wurde dagegen als Grau oder
Unbekannt eingeordnet. Pastellfarben, Schatten, Reflexe, Belichtung und
Weissabgleich beeinflussen das Ergebnis deutlich. Alle 24 Gruppen wurden
synthetisch getestet, nicht als vollstaendige reale Farbpalette validiert.
Der Benutzer akzeptiert den Prototyp in diesem Umfang; keine weitere
Kalibrierung. 60 fps wurden nicht erreicht. Schaerfung ist kein Autofokus.

## Starten

1. ESP32 mit eingesetzter Kamera auf der SunFounder-Erweiterung verwenden;
   Flachbandkabel nur ohne Strom stecken. USB direkt am ESP32 anschliessen.
2. Firmware mit ESP-IDF 6.1.1 bauen und flashen:

```powershell
cd firmware
idf.py build
idf.py -p COM4 flash
cd ..
```

3. Python mit tkinter verwenden und Abhaengigkeiten installieren:

```powershell
python -m pip install -r tools/requirements.txt
python tools/live_view.py
```

Die vorhandene lokale Codex-Python-Umgebung startet auch ueber
`tools/Start-LiveView.ps1`. Der aktuelle Viewer verwendet COM4; bei einem
Portwechsel `port.port` und die Anzeige in tools/live_view.py anpassen.
Nur ein Programm darf den seriellen Port oeffnen. Fenster schliessen gibt
ihn frei. Ein normaler Textmonitor zeigt bei 921600 Baud Binaerdaten.

## Einstellungen

Unter Kamera einstellen: Saettigung -4..4, zusaetzliche digitale Saettigung
100..250 Prozent, Schaerfung, Helligkeit, Kontrast, Rauschfilter,
JPEG-Qualitaet (kleiner ist besser), Weissabgleich, automatische Belichtung
und Spiegelung. Zu starke Verstaerkung kann Farben verfremden und clippen.
Standardwerte lassen sich mit einem Knopf wiederherstellen.

## Software und Nachweise

- C: Kameraanbindung, JPEG-Dekodierung, HSV-Klassifikation, UART-Protokoll.
- Python/tkinter/Pillow/pyserial: Livefenster, markierte Region und Regler.
- Fertiger Espressif-Kameratreiber 2.2.0 und esp_jpeg 1.3.2;
  genaue Abhaengigkeiten in firmware/dependencies.lock.
- [Testprotokoll](docs/test-plan.md), [Entscheidungen](docs/decisions.md),
  [Pinout](hardware/pinout.md), [Umgebung](docs/environment.md).
- Historische capture.py / monitor_color.py verwenden alte Textprotokolle;
  aktuelle Firmware nur mit live_view.py verwenden.

Hauptreferenz: [SunFounder-Kameraanleitung](https://docs.sunfounder.com/projects/esp32-starter-kit/de/latest/arduino/iot_projects/ar_iot_camera_web.html).
Kameratreiber: [espressif/esp32-camera](https://github.com/espressif/esp32-camera).
Hardwarefoto vom Benutzer; Vorschau ohne Standort-Metadaten. Private
Live-/Raumbilder unter tmp/ sind unversioniert und werden nicht publiziert.
