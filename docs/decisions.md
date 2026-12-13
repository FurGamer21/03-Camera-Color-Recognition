# Entscheidungen

| Entscheidung | Grund |
|---|---|
| SunFounder als Hauptreferenz | Vorhandenes Kit und Erweiterungsboard |
| Fertiger Espressif-Kameratreiber | OV3660-Unterstuetzung statt eigener Sensorinitialisierung |
| QVGA/JPEG in internem RAM | Vorhandener ESP32 ohne nachgewiesenen PSRAM; kleine Puffer |
| Zwei Puffer, neuestes Bild | Aufnahme und UART-Uebertragung ueberlappen, alte Bilder nicht aufstauen |
| Binaere JPEGs bei 921600 Baud | Hexkodierung und 115200 Baud waren zu langsam |
| Lokales PC-Fenster statt LCD | Benutzer bevorzugt sichtbares Kamerabild mit Farbnamen |
| HSV-Grenzen plus Pixelabstimmung | Nachvollziehbarer, kleiner Klassifikator ohne Modelltraining |
| 24 Gruppen | Benutzerwahl; keine unbegrenzte Farbpalette behaupten |
| Keine weitere Kalibrierung | Benutzer akzeptiert Grenzen und beendet den Prototyp |
| Keine privaten Raumbilder auf GitHub | Hardwarefoto und schematische UI reichen fuer das Portfolio |
