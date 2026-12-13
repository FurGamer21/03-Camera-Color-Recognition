import time
from pathlib import Path
import serial
out=Path('tmp/camera-test')
out.mkdir(parents=True,exist_ok=True)
port=serial.Serial(port=None,baudrate=115200,timeout=1)
port.dtr=port.rts=False
port.port='COM4'
received=0
with port, (out/'capture.log').open('w',encoding='utf-8') as log:
    deadline=time.monotonic()+35
    payload=None
    while time.monotonic()<deadline:
        line=port.readline().decode('ascii',errors='replace').strip()
        if not line: continue
        log.write(line+'\n')
        if line.startswith('JPEG_BEGIN '):
            _,seq,length,width,height=line.split()
            expected=int(length);payload=bytearray()
        elif line.startswith('JPEG_DATA ') and payload is not None:
            try: payload.extend(bytes.fromhex(line[10:]))
            except ValueError: payload=None
        elif line.startswith('JPEG_END ') and payload is not None:
            if len(payload)==expected and payload[:2]==b'\xff\xd8':
                path=out/f'frame-{seq}.jpg'
                path.write_bytes(payload)
                print(f'CAPTURE_OK {path} {width}x{height} {len(payload)} bytes',flush=True)
                received+=1
                if received>=3: break
            else: print('CAPTURE_INVALID',flush=True)
            payload=None
        elif not line.startswith('JPEG_'): print(line,flush=True)
print(f'VALID_FRAMES={received}')
raise SystemExit(0 if received>=3 else 1)
