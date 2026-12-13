# Kameratest - 13.12.2026

Status: Kamera-Grundfunktion bestanden. Farberkennung und LCD noch offen.

- ESP32-D0WD-V3 rev.3.1, COM4, UART 115200, ESP-IDF 6.1.1.
- espressif/esp32-camera 2.2.0, espressif/esp_jpeg 1.3.2 (dependencies.lock).
- Anwendungsimage 263056 Bytes; Build bestanden und Flash-Hash verifiziert.
- Sensor tatsaechlich erkannt: PID 0x3660, OV3660, SCCB-Adresse 0x3c.
- QVGA/JPEG, 320x240, Qualitaetswert 20, ein interner RAM-Puffer.
- Drei vollstaendige JPEG-Dateien empfangen: 3764, 3916 und 3865 Bytes.
- Letztes JPEG visuell geprueft: reales Raumbild erkennbar.
- Beim Start zweimal NO-SOI (JPEG-Startmarker fehlt); danach drei gueltige
  Bilder. Keine FB-OVF-Meldung im finalen Lauf. Kein Langzeitnachweis.
- Vorversuch bei 160x120/Qualitaet 15 lieferte drei Bilder, aber FB-OVF;
  deswegen Puffer durch QVGA vergroessert und Kompression erhoeht.

Private Raumbilder und das Hex-Rohprotokoll bleiben im lokalen Arbeitsbereich
tmp/camera-test und werden nicht als Git-Nachweis veroeffentlicht.
Aktuelle Firmware streamt Testbilder als Hexdaten ueber UART; keine WLAN-
Verbindung, keine Cloud und keine Farbauswertung. UART nach Test geschlossen.
