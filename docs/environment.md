# Entwicklungsumgebung

- NodeMCU ESP-32S V1.1, ESP32-D0WD-V3 rev.3.1, 4 MB Flash.
- SunFounder Kameraerweiterung, Modulaufdruck OV3660, erkannte PID 0x3660.
- ESP-IDF 6.1.1; Xtensa-Compiler aus lokaler Espressif-Installation.
- espressif/esp32-camera 2.2.0; espressif/esp_jpeg 1.3.2.
- Windows, COM4; Flash 115200, laufende Anwendung 921600 Baud.
- Hostklassifikator mit Clang 23.1.6, C11, -Wall -Wextra -Werror -pedantic.
- Python 3 mit tkinter, Pillow und pyserial; konkrete Pfade in Start-LiveView.ps1
  beziehen sich auf die vorhandene lokale Entwicklungsumgebung.
- Livebilder und Statusdateien bleiben in tmp/, keine Netzwerkverbindung.
