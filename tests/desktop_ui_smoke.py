#!/usr/bin/env python3
"""Exercise the real SDL desktop against a generated ROM in temporary user data.
Run: SDL_AUDIODRIVER=dummy xvfb-run -a -s '-screen 0 1280x800x24' python3 tests/desktop_ui_smoke.py ./build-cmake/CipherSNES
Requires Python 3, libX11, libXtst, Xvfb, and optionally ffprobe. No game ROMs or retained captures.
"""
import ctypes as C
import ctypes.util
import os
import pathlib
import re
import struct
import subprocess
import sys
import tempfile
import time

X=C.CDLL(ctypes.util.find_library('X11')); T=C.CDLL(ctypes.util.find_library('Xtst'))
X.XOpenDisplay.restype=C.c_void_p; X.XOpenDisplay.argtypes=[C.c_char_p]
X.XFlush.argtypes=[C.c_void_p]; X.XCloseDisplay.argtypes=[C.c_void_p]
X.XStringToKeysym.argtypes=[C.c_char_p]; X.XStringToKeysym.restype=C.c_ulong
X.XKeysymToKeycode.argtypes=[C.c_void_p,C.c_ulong]; X.XKeysymToKeycode.restype=C.c_uint
X.XSetInputFocus.argtypes=[C.c_void_p,C.c_ulong,C.c_int,C.c_ulong]
T.XTestFakeKeyEvent.argtypes=[C.c_void_p,C.c_uint,C.c_int,C.c_ulong]
T.XTestFakeMotionEvent.argtypes=[C.c_void_p,C.c_int,C.c_int,C.c_int,C.c_ulong]
T.XTestFakeButtonEvent.argtypes=[C.c_void_p,C.c_uint,C.c_int,C.c_ulong]
display=X.XOpenDisplay(None)
assert display,'X11 display required'

def key(name,hold=.12):
    k=X.XKeysymToKeycode(display,X.XStringToKeysym(name.encode())); assert k,name
    T.XTestFakeKeyEvent(display,k,1,0);X.XFlush(display);time.sleep(hold);T.XTestFakeKeyEvent(display,k,0,0);X.XFlush(display);time.sleep(.14)
def click(x,y):
    T.XTestFakeMotionEvent(display,0,left+x,top+y,0);X.XFlush(display);time.sleep(.09)
    T.XTestFakeButtonEvent(display,1,1,0);T.XTestFakeButtonEvent(display,1,0,0);X.XFlush(display);time.sleep(.16)
def wait_for(fn,timeout=8):
    end=time.monotonic()+timeout
    while time.monotonic()<end:
        r=fn()
        if r:return r
        time.sleep(.10)
    raise RuntimeError('condition not reached')
def mkrom(path):
    b=bytearray([0xea])*32768
    b[:23]=bytes([0xa9,0,0x8d,0x21,0x21,0xa9,0,0x8d,0x22,0x21,0xa9,0x7c,0x8d,0x22,0x21,0xa9,0x0f,0x8d,0x00,0x21,0x80,0xfe,0xea]); b[0x7fc0:0x7fd5]=b'CipherSNES UI TEST   '; b[0x7fd5:0x7fda]=bytes([0x20,0,5,0,1]); b[0x7fdc:0x7fe0]=bytes([0xff,0xff,0,0]);b[0x7ffc:0x7ffe]=bytes([0,0x80]);path.write_bytes(b)
with tempfile.TemporaryDirectory(prefix='ciphersnes-ui-') as td:
    d=pathlib.Path(td);rom=d/'synthetic.sfc';mkrom(rom);log=d/'log.txt';data=d/'data'/'HodgkinsStudios'/'CipherSNES';env={**os.environ,'XDG_DATA_HOME':str(d/'data'),'HOME':str(d/'home'),'SDL_AUDIODRIVER':'dummy','SDL_RENDER_DRIVER':'software'}
    with log.open('w') as f:
        p=subprocess.Popen([str(pathlib.Path(sys.argv[1]).resolve()),str(rom)],env=env,stdout=f,stderr=f)
        try:
            def window():
                t=subprocess.check_output(['xwininfo','-root','-tree'],text=True);m=re.search(r'(0x[0-9a-f]+) "CipherSNES - synthetic.sfc"',t);return int(m[1],16) if m else None
            win=wait_for(window);X.XSetInputFocus(display,win,1,0);X.XFlush(display);time.sleep(.3)
            info=subprocess.check_output(['xwininfo','-id',hex(win)],text=True);left=int(re.search(r'Absolute upper-left X:\s+(-?\d+)',info)[1]);top=int(re.search(r'Absolute upper-left Y:\s+(-?\d+)',info)[1]);
            # Enter/exit controller and about views using the same dropdown layout as CipherSMS.
            click(208,18);click(240,54);click(242,194);key('v');click(690,655);key('Escape');
            # Help > About; return must not close main window.
            click(790,18);click(750,54);key('Escape');assert p.poll() is None
            key('F5');wait_for(lambda:list((data/'SaveStates').glob('*.state')));key('F8');wait_for(lambda:'STATE LOADED' in log.read_text())
            key('F9');wait_for(lambda:list((data/'Screenshots').glob('*.png')))
            key('F10');time.sleep(.7);key('F12');wait_for(lambda:'VIDEO SAVED:' in log.read_text());video=wait_for(lambda:list((data/'Videos').glob('*.avi')))[0]
            if subprocess.call(['which','ffprobe'],stdout=subprocess.DEVNULL)==0:
                import json
                streams=json.loads(subprocess.check_output(['ffprobe','-v','error','-show_streams','-of','json',str(video)],text=True))['streams']; a=next(x for x in streams if x['codec_type']=='audio');v=next(x for x in streams if x['codec_type']=='video');assert a['channels']==2 and a['sample_rate']=='32000' and int(v['width'])>=256;print('AVI validated: stereo 32000 Hz,',v['width'],'x',v['height'])
            # TAS > Record Inputs and Stop Recording Inputs. Validate file and replay through the same loader using CLI.
            click(615,18);click(625,54);time.sleep(.5);click(615,18);click(625,86);movie=wait_for(lambda:list((data/'TAS').glob('*.tas')))[0];b=movie.read_bytes();assert b[:8]==b'CSNTAS1\0';n,count=struct.unpack_from('<II',b,8);assert count>0 and len(b)==16+n+count*4
            print('TAS recorded',count,'input frames')
            # Use the separate windowed/fullscreen hotkey and return to windowed.
            key('F11');key('F11');
            # Quit using window close semantics via Ctrl+Q.
            ctrl=X.XKeysymToKeycode(display,X.XStringToKeysym(b'Control_L'));T.XTestFakeKeyEvent(display,ctrl,1,0);X.XFlush(display);key('q');T.XTestFakeKeyEvent(display,ctrl,0,0);X.XFlush(display);assert p.wait(timeout=5)==0
            assert (data/'config'/'desktop.ini').is_file();print('Desktop event smoke PASS');print(log.read_text())
            replay=subprocess.run([str(pathlib.Path(sys.argv[1]).resolve()),str(rom),'--tas',str(movie),'--frames',str(count),'--unpaced'],env=env,capture_output=True,text=True,timeout=20);assert replay.returncode==0 and 'TAS PLAYBACK' in replay.stderr and f'frames={count}' in replay.stdout,replay.stdout+replay.stderr;print('TAS playback PASS:',count,'frames')
        finally:
            if p.poll() is None:p.terminate();p.wait(timeout=5)
            if p.returncode:print(log.read_text(),file=sys.stderr)
X.XCloseDisplay(display)
