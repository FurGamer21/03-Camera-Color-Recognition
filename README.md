# 03 - Camera Color Recognition

Ziel: 24 benannte Farbgruppen in einem mittleren Bildbereich erkennen und
auf LCD1602 anzeigen. Aktuelle Stufe: 24-Farben-Prototyp ueber USB-UART;
noch kein LCD angeschlossen. Details: [Farberkennung](docs/colors.md).

Board: NodeMCU ESP-32S V1.1 auf SunFounder Kameraerweiterung.
Sensoraufdruck: OV3660 (Fotos IMG_0915.JPG / IMG_0917.JPG).
USB direkt am ESP32, Power Pack beim ersten Test getrennt.

Fertiger Kameratreiber: espressif/esp32-camera, Version in
firmware/dependencies.lock. Eigene Anwendung in C, ESP-IDF 6.1.1.
QVGA-JPEG (320x240), ein Puffer in internem RAM, kein WLAN.
Der initiale Kameratest uebertrug JPEGs als Hexdaten zur visuellen Kontrolle.
Die aktuelle Firmware dekodiert JPEGs und sendet Farbnamen ueber UART 115200.
Er ersetzt die bisherige Sensorfirmware auf dem Board; Projekt 02 bleibt erhalten.

Hauptreferenz:
https://docs.sunfounder.com/projects/esp32-starter-kit/de/latest/arduino/iot_projects/ar_iot_camera_web.html
Treiber: https://github.com/espressif/esp32-camera
SunFounder-Belegung: c/codes/iot_2_camera_server/board_config.h und camera_pins.h
im Repository https://github.com/sunfounder/esp32-starter-kit

## Noch offen

- Reale Objekte mit bekannten Farben testen und Schwellen abstimmen.
- LCD auf kameraunabhaengige GPIOs legen, elektrische Pegel klaeren.
- Erkennungsrate der 24 Farbgruppen unter definiertem Licht pruefen.

## Liveansicht

Mit Python, tkinter, Pillow und pyserial: python tools/live_view.py.
Das Fenster liest COM4 bei 115200 Baud, zeigt JPEG und Farbname mit gleicher
Bildnummer sowie den zentralen Pruefbereich. Schliessen gibt den Port frei.
Keine Cloud, kein WLAN. Lokale Diagnosebilder unter tmp/camera-live sind
unversioniert. Waehrend das Fenster offen ist, keinen zweiten Monitor starten.
