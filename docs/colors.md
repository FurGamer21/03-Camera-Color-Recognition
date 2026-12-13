# 24-Farben-Prototyp

Status: Klassifikator implementiert und mit synthetischen RGB-Werten getestet.
Keine Kalibrierung und keine bestaetigte Erkennungsrate am Kamerabild.

Palette: Schwarz, Dunkelgrau, Grau, Hellgrau, Weiss, Rot, Dunkelrot, Rosa,
Pink, Orange, Braun, Dunkelbraun, Beige, Gelb, Hellgelb, Gruen, Hellgruen,
Dunkelgruen, Oliv, Blau, Hellblau, Dunkelblau, Tuerkis, Violett.

JPEG 320x240 wird auf RGB888 80x60 dekodiert. Die mittlere Haelfte in
beiden Achsen (40x30 Pixel, 1200 Pixel) wird klassifiziert. Jedes Pixel
stimmt anhand fester HSV-Grenzen fuer eine Farbe. Mindestens 60 Prozent
muessen uebereinstimmen, sonst Unbekannt. Der Gewinner muss in drei
aufeinanderfolgenden Bildern gleich sein, bevor er als Ergebnis ausgegeben
wird; vorher Unbekannt. Die Prozentzahl misst Pixeluebereinstimmung,
keine statistische Wahrscheinlichkeit oder garantierte Genauigkeit.

USB-Ausgabe etwa alle 500 ms plus Erfassungs-/Rechenzeit:
COLOR n name=... candidate=... agreement=... stable=...
Kein LCD angeschlossen. tools/monitor_color.py liest die Ausgabe begrenzt aus.
Fuer reale Tests: matte, einfarbige Objekte bei gleichmaessigem weissem
Licht; Objekt muss zentralen Bildbereich ausfuellen. Reflexe, Schatten,
Weissabgleich und Belichtung koennen besonders Grau/Weiss/Schwarz,
Braun/Orange/Beige und Hell-/Dunkelvarianten veraendern.

Hosttest: test_color.c gegen originalen color.c mit C11 und
-Wall -Wextra -Werror gebaut; 24 RGB-Anker sowie mittlere Region,
50/50-Mischung und ungueltige Argumente bestanden. Das prueft die
Implementierung, nicht die Klassifikationsguete an echten Objekten.

Livefenster am 13.12.2026: 10 aufeinanderfolgende Bilder mit zugeordnetem
Farbergebnis dargestellt, keine Python-Fehler im Startprotokoll. Graue
Bildmitte visuell bestaetigt. Der blaue Testgegenstand wurde vorher als Grau
erkannt; Farbwiedergabe und Beleuchtung sind weiterhin zu untersuchen.

## Fluessigere Liveansicht und Kamerasaettigung (13.12.2026)

Binare JPEG-Uebertragung bei 921600 Baud ersetzt Hextext bei 115200 Baud.
Die feste Schleifenpause wurde von 500 auf 20 ms reduziert. Aufloesung
320x240 und JPEG-Qualitaetswert 20 bleiben gleich. Gemessen: etwa 4,7
angezeigte Bilder/s statt zuvor etwa 0,8; szenenabhaengig, kein 30-fps-Video.
GUI zeigt die gemessene Bildrate. Sequenznummer verbindet Bild und Farbergebnis.

OV3660-Saettigung direkt im Sensor: -4 bis +4, Startwert +1, neutral 0.
Regler sendet SAT n zur Kamera; bestaetigter Sensorwert steht im Fenster.
Mehr Saettigung kann Pastellfarben sichtbarer machen, veraendert aber ihre
Darstellung und Klassifikation; neue Genauigkeitsmessung erforderlich.

Build und Flash-Hashpruefung bestanden; laufendes Fenster empfing bei
Pruefung 22 Bilder mit 4,67 fps und Kamera-Saettigung +1. Kein Pythonfehler
im Startprotokoll. Hostklassifikator blieb unveraendert. Alte capture.py
und monitor_color.py dienen dem historischen Textprotokoll; aktuell
ausschliesslich tools/live_view.py fuer das neue binaere Protokoll nutzen.
