# Eigene Komponenten

Pro Modul einen Ordner mit CMakeLists.txt, Quellcode und include/ anlegen.
Komponenten mit idf_component_register registrieren. Komponententests kommen in
components/<modul>/test/ mit eigenem CMakeLists.txt und REQUIRES unity <modul>.
Diese Tests werden nicht automatisch durch den normalen Firmware-Build ausgefuehrt.