# 03-Camera-Color-Recognition

ESP-IDF-Projektgeruest. Board, ESP-IDF-Version und Pinbelegung sind noch festzulegen.
Die Start-Firmware schreibt nur eine Meldung; sie steuert keine GPIOs an.

## Struktur
- docs/: Anforderungen, Entscheidungen, Testprotokoll und Aenderungsprotokoll
- hardware/: Schaltplan, Pinbelegung, Stueckliste, Datenblaetter und Fotos
- firmware/: eigenstaendiges ESP-IDF-Projekt mit main/, components/ und test/

## Build und Flash
In einer aktivierten ESP-IDF-Shell:
```powershell
cd firmware
idf.py set-target esp32 # erst exaktes Board/SoC pruefen
idf.py menuconfig
idf.py build
idf.py -p COMx flash monitor
```
COMx durch den echten Port ersetzen. Vor dem Flashen hardware/pinout.md ausfuellen.
Die tatsaechlich verwendete SDK-Version in docs/environment.md eintragen.

## Versionierung
Dieses Verzeichnis ist ein eigenes Git-Repository. Siehe ../CONVENTIONS.md
(bei Projekten direkt unter Embedded-Projects). Kleine abgeschlossene Aenderungen
committen; getestete Releases mit annotierten Tags v0.1.0, v0.2.0, v1.0.0 markieren.