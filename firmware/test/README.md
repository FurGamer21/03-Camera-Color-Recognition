# Klassifikator-Hosttest

Die unter host/ liegende Testsuite baut den echten color.c ohne ESP32.
24 RGB-Anker pruefen die gewaehlten Regeln, nicht reale Farbgenauigkeit.
Zusaetzlich: zentrale ROI, uneindeutige 50/50-Mischung, ungueltige Argumente.
Assertions bleiben auch im Release-Build aktiv.

```powershell
cmake -S firmware/test/host -B tmp/host-debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build tmp/host-debug
ctest --test-dir tmp/host-debug --output-on-failure
```

Mit -DCMAKE_BUILD_TYPE=Release und einem separaten Buildordner wiederholen.
Die separate ESP-IDF-Unity-App im uebergeordneten Verzeichnis ist nur ein
unbenutztes Vorlagengeruest; sie ist kein Testnachweis fuer dieses Projekt.
