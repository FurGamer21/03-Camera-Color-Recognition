"""Local USB camera viewer; no network server or cloud upload."""
import io
import json
import queue
import re
import sys
import threading
import time
from collections import deque
from pathlib import Path
import tkinter as tk
from tkinter import ttk
from PIL import Image, ImageTk, ImageStat, ImageEnhance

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
commands=queue.Queue()

def offer(value):
    try: events.put_nowait(value)
    except queue.Full:
        try: events.get_nowait()
        except queue.Empty: pass
        try: events.put_nowait(value)
        except queue.Full: pass

def worker():
    port=serial.Serial(port=None,baudrate=921600,timeout=0.25)
    port.dtr=port.rts=False;port.port='COM4'
    try:
        with port:
            while not stop.is_set():
                pending={}
                while not commands.empty():
                    try:
                        command=commands.get_nowait();pending[command.split()[1]]=command
                    except queue.Empty: break
                for command in pending.values():port.write(command)
                line=port.readline().decode('ascii',errors='replace').strip()
                if line.startswith('ACK '):
                    offer(('ack',line));continue
                if not line.startswith('FRAME '):continue
                parts=line.split()
                if len(parts)!=11:continue
                _,seq,length,width,height,color,candidate,agreement,streak,saturation,gain=parts
                try: expected=int(length)
                except ValueError:continue
                if not 0<expected<150000:continue
                payload=bytearray();deadline=time.monotonic()+2
                while len(payload)<expected and time.monotonic()<deadline and not stop.is_set():
                    payload.extend(port.read(expected-len(payload)))
                if len(payload)!=expected:continue
                try:
                    im=Image.open(io.BytesIO(payload));im.load()
                    if im.size==(320,240):
                        offer(('frame',im,(seq,color,candidate,agreement,streak,saturation,gain),bytes(payload)))
                except (OSError,ValueError):continue
    except Exception as exc: offer(('error',str(exc)))

root=tk.Tk();root.title('Projekt 03 - Kamera und Farberkennung')
root.geometry('1110x720');root.minsize(1080,690)
root.configure(bg='#132e40')
tk.Label(root,text='Kamera-Farberkennung',font=('Segoe UI',22,'bold'),bg='#132e40',fg='white').pack(anchor='w',padx=24,pady=(18,2))
tk.Label(root,text='OV3660 · ESP32 · 24 Farbgruppen · USB lokal',font=('Segoe UI',11),bg='#132e40',fg='#b9d1db').pack(anchor='w',padx=24,pady=(0,16))
body=tk.Frame(root,bg='#132e40');body.pack(fill='both',expand=True,padx=24)
canvas=tk.Canvas(body,width=640,height=480,bg='#07151e',highlightthickness=0)
canvas.grid(row=0,column=0,sticky='n')
panel=tk.Frame(body,bg='#1e4051',width=380,height=500);panel.grid(row=0,column=1,padx=(18,0),sticky='n');panel.grid_propagate(False)
tk.Label(panel,text='ERKANNTE FARBE',font=('Segoe UI',10,'bold'),bg='#1e4051',fg='#a6ced4').pack(anchor='w',padx=18,pady=(22,10))
name=tk.Label(panel,text='Warte auf Bild …',font=('Segoe UI',23,'bold'),bg='#1e4051',fg='white',wraplength=275,justify='left');name.pack(anchor='w',padx=18)
tabs=ttk.Notebook(panel);tabs.pack(fill='both',expand=True,padx=12,pady=12)
info_tab=tk.Frame(tabs,bg='#1e4051');settings_tab=tk.Frame(tabs,bg='#1e4051')
tabs.add(info_tab,text='Erkennung');tabs.add(settings_tab,text='Kamera einstellen')
details=tk.Label(info_tab,text='',font=('Segoe UI',11),bg='#1e4051',fg='#d6e5e9',justify='left',wraplength=325);details.pack(anchor='w',padx=8,pady=12)
tk.Label(info_tab,text='Objekt in den grünen Rahmen halten.\n\nPixelübereinstimmung ist keine Genauigkeitsgarantie.\n\nZusätzliche digitale Sättigung verändert Bild UND Klassifikation.\n\nUnter Kamera einstellen findest du alle Regler.',font=('Segoe UI',11),bg='#1e4051',fg='#d6e5e9',justify='left',wraplength=325).pack(anchor='w',padx=8,pady=10)
settings_canvas=tk.Canvas(settings_tab,bg='#1e4051',highlightthickness=0)
scroll=ttk.Scrollbar(settings_tab,orient='vertical',command=settings_canvas.yview)
scroll.pack(side='right',fill='y');settings_canvas.pack(side='left',fill='both',expand=True)
settings_canvas.configure(yscrollcommand=scroll.set)
controls=tk.Frame(settings_canvas,bg='#1e4051');settings_canvas.create_window((0,0),window=controls,anchor='nw')
controls.bind('<Configure>',lambda e:settings_canvas.configure(scrollregion=settings_canvas.bbox('all')))
variables={}
defaults={}
def send(key,value):commands.put(f'SET {key} {int(float(value))}\n'.encode())
def slider(key,title,lo,hi,value):
    defaults[key]=value
    tk.Label(controls,text=title,font=('Segoe UI',10,'bold'),bg='#1e4051',fg='white').pack(anchor='w',padx=8,pady=(10,0))
    variable=tk.IntVar(value=value);variables[key]=variable
    widget=tk.Scale(controls,from_=lo,to=hi,orient='horizontal',variable=variable,
                    bg='#1e4051',fg='white',highlightthickness=0,length=300,
                    command=lambda v,k=key:send(k,v))
    widget.pack(anchor='w',padx=8)
slider('saturation','Kamera-Sättigung (-4 bis +4)',-4,4,1)
slider('color_gain','Zusätzliche digitale Sättigung (%)',100,250,100)
slider('sharpness','Schärfung (kein Autofokus)',-3,3,0)
slider('brightness','Helligkeit',-3,3,0)
slider('contrast','Kontrast',-3,3,0)
slider('denoise','Rauschfilter',0,8,0)
slider('quality','JPEG: kleiner = besser, größer = schneller',10,40,20)
tk.Label(controls,text='Weißabgleich',font=('Segoe UI',10,'bold'),bg='#1e4051',fg='white').pack(anchor='w',padx=8,pady=(10,0))
wb=ttk.Combobox(controls,state='readonly',values=['Automatisch','Sonne','Wolken','Bürolicht','Warmlicht'],width=28)
wb.current(0);wb.pack(anchor='w',padx=8,pady=4);wb.bind('<<ComboboxSelected>>',lambda e:send('wb_mode',wb.current()))
for key,title,default in [('exposure_auto','Automatische Belichtung',1),('mirror','Horizontal spiegeln',0),('flip','Vertikal spiegeln',0)]:
    variables[key]=tk.IntVar(value=default);defaults[key]=default
    tk.Checkbutton(controls,text=title,variable=variables[key],command=lambda k=key:send(k,variables[k].get()),bg='#1e4051',fg='white',selectcolor='#132e40').pack(anchor='w',padx=8,pady=4)
def reset_settings():
    for key,value in defaults.items():variables[key].set(value);send(key,value)
    wb.current(0);send('wb_mode',0)
ttk.Button(controls,text='Standardwerte wiederherstellen',command=reset_settings).pack(anchor='w',padx=8,pady=12)
settings_feedback=tk.Label(controls,text='Regler werden an Kamera übertragen.',font=('Segoe UI',9),bg='#1e4051',fg='#b9d1db',wraplength=300);settings_feedback.pack(anchor='w',padx=8,pady=(0,12))
status=tk.Label(root,text='Verbinde mit COM4 …',font=('Segoe UI',10),bg='#132e40',fg='#b9d1db');status.pack(anchor='w',padx=24,pady=12)
last_frame=0;frame_count=0;photo=None
times=deque(maxlen=40)
def tick():
    global photo,last_frame,frame_count
    try:
        while True:
            event=events.get_nowait()
            if event[0]=='ack':
                settings_feedback.configure(text=event[1]);continue
            if event[0]=='error':
                name.configure(text='Verbindung prüfen');status.configure(text=event[1]);continue
            _,im,result,jpeg=event
            seq,color,candidate,agreement,streak,saturation,gain=result
            im=ImageEnhance.Color(im).enhance(int(gain)/100)
            names={'Weiss':'Weiß','Gruen':'Grün','Hellgruen':'Hellgrün','Dunkelgruen':'Dunkelgrün','Tuerkis':'Türkis'}
            photo=ImageTk.PhotoImage(im.resize((640,480),Image.Resampling.BILINEAR))
            canvas.delete('all');canvas.create_image(0,0,image=photo,anchor='nw')
            canvas.create_rectangle(160,120,480,360,outline='#29f5c2',width=3)
            canvas.create_text(168,108,text='Prüfbereich',fill='#29f5c2',anchor='w',font=('Segoe UI',11,'bold'))
            roi=im.crop((80,60,240,180));mean=tuple(round(x) for x in ImageStat.Stat(roi).mean)
            name.configure(text=names.get(color,color))
            details.configure(text=f'Kandidat: {names.get(candidate,candidate)}\nPixelübereinstimmung: {agreement} %\nStabile Bilder: {streak} / 3\nRGB-Mittel: {mean}\nKamera-Sättigung: {int(saturation):+d}\nDigitale Sättigung: {gain} %')
            frame_count+=1;last_frame=time.monotonic()
            times.append(last_frame)
            fps=(len(times)-1)/(times[-1]-times[0]) if len(times)>1 and times[-1]>times[0] else 0
            status.configure(text=f'Live · {fps:.1f} Bilder/s · Bild {seq} · 320 × 240 · COM4 / 921600 Baud')
            (state_dir/'latest.jpg').write_bytes(jpeg)
            (state_dir/'status.json').write_text(json.dumps({'frames':frame_count,'sequence':seq,'color':color,'candidate':candidate,'agreement':int(agreement),'rgb_mean':mean,'saturation':int(saturation),'digital_saturation':int(gain),'fps':round(fps,2),'timestamp':time.time()}),encoding='utf-8')
    except queue.Empty:pass
    if last_frame and time.monotonic()-last_frame>5:
        name.configure(text='Kein aktuelles Bild');status.configure(text='Seit über 5 Sekunden kein Bild - USB-Verbindung prüfen.')
    root.after(10,tick)
def close():
    stop.set();root.destroy()
root.protocol('WM_DELETE_WINDOW',close)
threading.Thread(target=worker,daemon=True).start()
root.after(100,tick);root.mainloop()
