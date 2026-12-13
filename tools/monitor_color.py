import time
from pathlib import Path
import serial
out=Path('tmp/camera-test/color-run.log')
out.parent.mkdir(parents=True,exist_ok=True)
port=serial.Serial(port=None,baudrate=115200,timeout=1)
port.dtr=port.rts=False
port.port='COM4'
count=0
with port,out.open('w',encoding='utf-8') as log:
    deadline=time.monotonic()+14
    while time.monotonic()<deadline:
        line=port.readline().decode(errors='replace').strip()
        if line:
            print(line,flush=True);log.write(line+'\n')
            if line.startswith('COLOR '):count+=1
print(f'COLOR_FRAMES={count}')
raise SystemExit(0 if count>=5 else 1)
