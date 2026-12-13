# Kameratest - Pinbelegung

SunFounder-Beispiel waehlt CAMERA_MODEL_AI_THINKER.
Kameramodul am 24-poligen FPC-Stecker der Erweiterung; keine Einzelverdrahtung.

| Signal | GPIO |
|---|---:|
| PWDN | 32 |
| RESET | unbeschaltet (-1) |
| XCLK | 0 |
| SCCB SDA / SCL | 26 / 27 |
| D0..D7 | 5, 18, 19, 21, 36, 39, 34, 35 |
| VSYNC / HREF / PCLK | 25 / 23 / 22 |

LCD, DHT11, SD-Karte und weitere Verbraucher fuer diesen Test nicht angeschlossen.
Die alte LCD-Belegung 21/22 kollidiert mit Kamerasignalen.
