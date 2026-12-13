# 03 - Camera Color Recognition

Ziel: 24 benannte Farbgruppen in einem mittleren Bildbereich erkennen und
auf LCD1602 anzeigen. Aktuelle Stufe: OV3660-Kameratest ueber USB-UART;
noch keine Farberkennung und kein LCD angeschlossen.

Board: NodeMCU ESP-32S V1.1 auf SunFounder Kameraerweiterung.
Sensoraufdruck: OV3660 (Fotos IMG_0915.JPG / IMG_0917.JPG).
USB direkt am ESP32, Power Pack beim ersten Test getrennt.

Fertiger Kameratreiber: espressif/esp32-camera, Version in
firmware/dependencies.lock. Eigene Anwendung in C, ESP-IDF 6.1.1.
QVGA-JPEG (320x240), ein Puffer in internem RAM, kein WLAN.
Der Test uebertraegt JPEGs als Hexdaten ueber UART 115200 zur visuellen Kontrolle.
Er ersetzt die bisherige Sensorfirmware auf dem Board; Projekt 02 bleibt erhalten.

Hauptreferenz:
https://docs.sunfounder.com/projects/esp32-starter-kit/de/latest/arduino/iot_projects/ar_iot_camera_web.html
Treiber: https://github.com/espressif/esp32-camera
SunFounder-Belegung: c/codes/iot_2_camera_server/board_config.h und camera_pins.h
im Repository https://github.com/sunfounder/esp32-starter-kit

## Noch offen

- Kamerasensor erkennen und drei vollstaendige JPEGs empfangen.
- Bildinhalt, Belichtung und Orientierung kontrollieren.
- LCD auf kameraunabhaengige GPIOs legen, elektrische Pegel klaeren.
- 24 Farbgruppen entwickeln und am realen Aufbau testen.
