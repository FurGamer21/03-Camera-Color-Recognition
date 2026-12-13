$ErrorActionPreference = 'Stop'
$cameraPython = Join-Path $env:USERPROFILE '.cache\codex-runtimes\codex-primary-runtime\dependencies\python\pythonw.exe'
if (!(Test-Path -LiteralPath $cameraPython)) { throw 'Lokale Python-Umgebung fehlt. Python mit tkinter, Pillow und pyserial installieren; dann python tools/live_view.py starten.' }
$cameraScript = Join-Path $PSScriptRoot 'live_view.py'
Start-Process -FilePath $cameraPython -ArgumentList ('"' + $cameraScript + '"') -WorkingDirectory (Split-Path $PSScriptRoot -Parent) -WindowStyle Hidden
