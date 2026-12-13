# Testprotokoll v0.1.0 - 13.12.2026

Status: abgeschlossener Lernprototyp mit dokumentierten Einschraenkungen.
Firmwarekern vor Abschlussdokumentation: Commit 1096e87. Release-Tag v0.1.0
enthaelt denselben Firmwarekern plus reproduzierbare Tests und Dokumentation.

| Pruefung | Ergebnis / Nachweis |
|---|---|
| Kameraerkennung | OV3660, PID 0x3660, SCCB 0x3c tatsaechlich erkannt |
| JPEG-Grundtest | Drei vollstaendige 320x240-Bilder (3764/3916/3865 Bytes), Inhalt visuell geprueft |
| Firmware | ESP-IDF-6.1.1-Build erfolgreich, App 289216 Bytes, Flash per Hash verifiziert |
| Reine Farbsoftware | 24 RGB-Anker sowie mittlere Region, Mischbild und ungueltige Argumente bestanden |
| Rot real | 25 aufeinanderfolgende Ausgaben Rot mit 100 Prozent Pixeluebereinstimmung |
| Blau real | Nicht bestanden: Grau/Unbekannt. Kein vollstaendiger realer 24-Farben-Nachweis |
| Livefenster | Bild, Rahmen und Farbanzeige visuell geprueft; mehrere hundert Frames empfangen |
| Bildrate | Zuerst etwa 0,8 fps, dann 4,7 fps, zuletzt etwa 6-7 fps; szenenabhaengige GUI-Messung |
| Regler | Digitale Saettigung 145 Prozent sichtbar uebernommen; Schaerfung +1 mit ACK sharpness 1 0 bestaetigt |
| Benutzerabnahme | Funktioniert bedingt, etwas verbessert; keine weitere Kalibrierung gewuenscht |

Anfangs bei QQVGA Pufferueberlaeufe; QVGA/JPEG erhoehte den Puffer.
Im ersten finalen Kameragrundtest wurden beim Start zwei Frames ohne
JPEG-Startmarker verworfen; danach drei gueltige Bilder. Binaeruebertragung,
zwei Puffer und kurze Pause verbessern die Anzeige, kein garantierter Takt.

Nicht nachgewiesen: objektive Farbpraezision, alle Regler in allen Kombinationen,
Langzeitverhalten, Wiederverbindung nach USB-Abziehen, 60 fps. Die
Mehrheitsquote ist keine Erkennungswahrscheinlichkeit. Weitere Details und
historische Entwicklung: colors.md. Private Rohbilder werden nicht publiziert.

Abschlusspruefung: reproduzierbarer Host-CMake-Build aus dem Repository mit
Clang 23.1.6. Debug und Release: jeweils 1/1 CTest bestanden. Assertions
sind auch unter NDEBUG aktiv. PDF-Seitenzahl, Verlinkung und Layout auf
allen sechs Seiten geprueft. Firmware bei diesen Dokumentationsaenderungen
unveraendert; letzte App-Flashpruefung bezieht sich auf den Firmwarekern.
