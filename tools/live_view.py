"""Local USB camera viewer; no network server or cloud upload."""
import io
import json
import queue
import re
import sys
import threading
import time
from pathlib import Path
import tkinter as tk
from tkinter import ttk
from PIL import Image, ImageTk, ImageStat

# pyserial is already installed in the ESP-IDF environment (pure Python).
try:
    import serial
except ImportError:
    sys.path.append(r'C:\Espressif\tools\python\v6.1.1\venv\Lib\site-packages')
    import serial

state_dir=Path(__file__).resolve().parents[1]/'tmp'/'camera-live'
state_dir.mkdir(parents=True,exist_ok=True)
events=queue.Queue(maxsize=2)
stop=threading.Event()
pattern=re.compile(r'COLOR (\d+) name=(\S+) candidate=(\S+) agreement=(\d+)% stable=(\d+)')

def offer(value):
    try: events.put_nowait(value)
    except queue.Full:
        try: events.get_nowait()
        except queue.Empty: pass
        try: events.put_nowait(value)
        except queue.Full: pass

def worker():
    port=serial.Serial(port=None,baudrate=115200,timeout=1)
    port.dtr=port.rts=False;port.port='COM4'
    try:
        with port:
            payload=None;result=None
            while not stop.is_set():
                line=port.readline().decode('ascii',errors='replace').strip()
                match=pattern.fullmatch(line)
                if match: result=match.groups()
                elif line.startswith('JPEG_BEGIN '):
                    _,seq,length,width,height=line.split()
                    expected=int(length)
                    payload=bytearray() if 0<expected<150000 else None
                elif line.startswith('JPEG_DATA ') and payload is not None:
                    try: payload.extend(bytes.fromhex(line[10:]))
                    except ValueError: payload=None
                    if payload is not None and len(payload)>expected:payload=None
                elif line.startswith('JPEG_END ') and payload is not None:
                    if len(payload)==expected and result and result[0]==seq:
                        im=Image.open(io.BytesIO(payload));im.load()
                        if im.size==(320,240):offer(('frame',im,result,bytes(payload)))
                    payload=None
    except Exception as exc: offer(('error',str(exc)))

root=tk.Tk();root.title('Projekt 03 - Kamera und Farberkennung')
root.geometry('1040x690');root.minsize(1000,660)
root.configure(bg='#132e40')
tk.Label(root,text='Kamera-Farberkennung',font=('Segoe UI',22,'bold'),bg='#132e40',fg='white').pack(anchor='w',padx=24,pady=(18,2))
tk.Label(root,text='OV3660 · ESP32 · 24 Farbgruppen · USB lokal',font=('Segoe UI',11),bg='#132e40',fg='#b9d1db').pack(anchor='w',padx=24,pady=(0,16))
body=tk.Frame(root,bg='#132e40');body.pack(fill='both',expand=True,padx=24)
canvas=tk.Canvas(body,width=640,height=480,bg='#07151e',highlightthickness=0)
canvas.grid(row=0,column=0,sticky='n')
panel=tk.Frame(body,bg='#1e4051',width=310,height=480);panel.grid(row=0,column=1,padx=(18,0),sticky='n');panel.grid_propagate(False)
tk.Label(panel,text='ERKANNTE FARBE',font=('Segoe UI',10,'bold'),bg='#1e4051',fg='#a6ced4').pack(anchor='w',padx=18,pady=(22,10))
name=tk.Label(panel,text='Warte auf Bild …',font=('Segoe UI',23,'bold'),bg='#1e4051',fg='white',wraplength=275,justify='left');name.pack(anchor='w',padx=18)
details=tk.Label(panel,text='',font=('Segoe UI',11),bg='#1e4051',fg='#d6e5e9',justify='left',wraplength=275);details.pack(anchor='w',padx=18,pady=20)
tk.Label(panel,text='Den Gegenstand in den markierten Bereich halten.\n\nPixelübereinstimmung ist keine Genauigkeitsgarantie.\n\nLicht, Schatten und Glanz beeinflussen das Ergebnis.',font=('Segoe UI',11),bg='#1e4051',fg='#d6e5e9',justify='left',wraplength=270).pack(anchor='w',padx=18,pady=10)
status=tk.Label(root,text='Verbinde mit COM4 …',font=('Segoe UI',10),bg='#132e40',fg='#b9d1db');status.pack(anchor='w',padx=24,pady=12)
last_frame=0;frame_count=0;photo=None
def tick():
    global photo,last_frame,frame_count
    try:
        while True:
            event=events.get_nowait()
            if event[0]=='error':
                name.configure(text='Verbindung prüfen');status.configure(text=event[1]);continue
            _,im,result,jpeg=event
            seq,color,candidate,agreement,streak=result
            names={'Weiss':'Weiß','Gruen':'Grün','Hellgruen':'Hellgrün','Dunkelgruen':'Dunkelgrün','Tuerkis':'Türkis'}
            photo=ImageTk.PhotoImage(im.resize((640,480),Image.Resampling.BILINEAR))
            canvas.delete('all');canvas.create_image(0,0,image=photo,anchor='nw')
            canvas.create_rectangle(160,120,480,360,outline='#29f5c2',width=3)
            canvas.create_text(168,108,text='Prüfbereich',fill='#29f5c2',anchor='w',font=('Segoe UI',11,'bold'))
            roi=im.crop((80,60,240,180));mean=tuple(round(x) for x in ImageStat.Stat(roi).mean)
            name.configure(text=names.get(color,color))
            details.configure(text=f'Kandidat: {names.get(candidate,candidate)}\nPixelübereinstimmung: {agreement} %\nStabile Bilder: {streak} / 3\nRGB-Mittel im JPEG: {mean}')
            frame_count+=1;last_frame=time.monotonic()
            status.configure(text=f'Live · Bild {seq} · 320 × 240 Pixel · COM4 / 115200 Baud')
            (state_dir/'latest.jpg').write_bytes(jpeg)
            (state_dir/'status.json').write_text(json.dumps({'frames':frame_count,'sequence':seq,'color':color,'candidate':candidate,'agreement':int(agreement),'rgb_mean':mean,'timestamp':time.time()}),encoding='utf-8')
    except queue.Empty:pass
    if last_frame and time.monotonic()-last_frame>5:
        name.configure(text='Kein aktuelles Bild');status.configure(text='Seit über 5 Sekunden kein Bild - USB-Verbindung prüfen.')
    root.after(100,tick)
def close():
    stop.set();root.destroy()
root.protocol('WM_DELETE_WINDOW',close)
threading.Thread(target=worker,daemon=True).start()
root.after(100,tick);root.mainloop()
