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
