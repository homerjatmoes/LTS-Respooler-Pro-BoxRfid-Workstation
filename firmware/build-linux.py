"""Builds one of the two sketches on Linux without the Arduino IDE:

  python3 firmware/build-linux.py respooler OUTPUT_FOLDER
  python3 firmware/build-linux.py touchscreen OUTPUT_FOLDER

BOXRFID_TOOLCHAIN (default ./toolchain) has to hold:
  x_esp32-core-3.3.8/, x_esp32-libs-3.3.8/   the two zips of the arduino-esp32 3.3.8 release on GitHub, unpacked
  xtensa-esp-elf/                            crosstool-NG esp-14.2.0_20260121, x86_64-linux-gnu
  v/                                         a Python venv with esptool 5
  lib/  ArduinoJson 7.4.2, and
        for the touchscreen: TFT_eSPI 2.5.43, XPT2046_Touchscreen 1.4, Adafruit-PN532 bf9f3f3, Adafruit_BusIO 3b83642
        for the respooler: NimBLE-Arduino 2.3.6, TMCStepper 0.7.3, Adafruit_NeoPixel 1.15.1
Writes app.bin, which goes at 0x10000, and full.bin, which goes at 0x0 on a new board.
Extended from build-linux.py in BoxRFID-Touch-Qidi-HEX-Picker, CC BY-NC-SA 4.0.
"""
import sys,os,re,glob,shutil,subprocess
from concurrent.futures import ThreadPoolExecutor
T=os.path.abspath(os.environ.get('BOXRFID_TOOLCHAIN','toolchain')); C=T+'/x_esp32-core-3.3.8/esp32-core-3.3.8'; S=T+'/x_esp32-libs-3.3.8/esp32-libs'; X=T+'/xtensa-esp-elf/bin/xtensa-esp32-elf-'; L=T+'/lib'
which,out=sys.argv[1:3]; here=os.path.dirname(os.path.abspath(__file__)); ino=f'{here}/{which}/{which}.ino'; R=which=='respooler'
out=os.path.abspath(out); os.makedirs(out,exist_ok=True); common=os.path.abspath(out)+'/common'; os.makedirs(common,exist_ok=True)
# prototypes, as the Arduino IDE adds them
src=open(ino).read(); lines=src.split('\n'); first=None; protos=[]
for i,l in enumerate(lines):
    m=re.match(r'^((?:static |inline )*[A-Za-z_][\w:<>]*[\s&*]+[\w]+\([^=;]*\)) *\{',l)
    if m and not re.match(r'^(if|else|for|while|switch|struct|enum)\b',l):
        if first is None: first=i
        protos.append(m.group(1)+';')
have=set(x.strip() for x in lines if x.rstrip().endswith(';'))
protos=[p for p in protos if p not in have and 'inline' not in p]
name=os.path.basename(ino)
cpp=out+'/sketch.ino.cpp'
open(cpp,'w').write('#include <Arduino.h>\n#line 1 "%s"\n'%name+'\n'.join(lines[:first])+'\n'+'\n'.join(protos)+'\n#line %d "%s"\n'%(first+1,name)+'\n'.join(lines[first:]))
if R:
    V,B='esp32','ESP32_DEV'
    libs=[C+'/libraries/'+x+'/src' for x in ('SPI','Preferences')]+[L+'/NimBLE-Arduino/src',L+'/TMCStepper/src',L+'/Adafruit_NeoPixel',L+'/ArduinoJson/src']
else:
    V,B='jczn_2432s028r','ESP32_2432S028R'
    libs=[C+'/libraries/'+x+'/src' for x in ('Wire','SPI','WiFi','Network','ESPmDNS','SD','FS','Preferences','SPIFFS')]+[L+'/TFT_eSPI',L+'/XPT2046_Touchscreen',L+'/Adafruit-PN532',L+'/Adafruit_BusIO',L+'/ArduinoJson/src']
    shutil.copy(f'{here}/touchscreen/User_Setup.h',L+'/TFT_eSPI/User_Setup.h')
FS=['-DF_CPU=240000000L','-DARDUINO=10607','-DARDUINO_'+B,'-DARDUINO_ARCH_ESP32',f'-DARDUINO_BOARD="{B}"',f'-DARDUINO_VARIANT="{V}"','-DARDUINO_PARTITION_default','-DARDUINO_HOST_OS="linux"','-DARDUINO_FQBN="esp32:esp32:'+V+'"','-DESP32=ESP32','-DCORE_DEBUG_LEVEL=0','-DARDUINO_USB_CDC_ON_BOOT=0',f'@{S}/flags/defines','-iprefix',S+'/include/',f'@{S}/flags/includes',f'-I{S}/dio_qspi/include',f'-I{C}/cores/esp32',f'-I{C}/variants/{V}',f'-I{here}/{which}']+['-I'+l for l in libs]
def srcs(d,rec):
    r=[]
    for e in('c','cpp','S'): r+=glob.glob(d+('/**/*.' if rec else '/*.')+e,recursive=rec)
    return sorted(r)
core=srcs(C+'/cores/esp32',True)+srcs(C+'/variants/'+V,True)
lib=[f for l in libs if not l.startswith(L+'/ArduinoJson') for f in srcs(l,not l.startswith(L) or l.endswith('/src'))]
def cc(f):
    o=(out if f==cpp else common)+'/'+re.sub(r'\W','_',f.replace(T,'').replace(out,''))+'.o'
    if f!=cpp and os.path.exists(o): return o,0,''
    e=f.rsplit('.',1)[1]; k={'c':['gcc','c_flags'],'cpp':['g++','cpp_flags'],'S':['gcc','S_flags']}[e]
    r=subprocess.run([X+k[0]]+(['-x','assembler-with-cpp'] if e=='S' else [])+['-c',f'@{S}/flags/{k[1]}','-w','-Os']+FS+[f,'-o',o],capture_output=True,text=True)
    return o,r.returncode,r.stderr
with ThreadPoolExecutor(os.cpu_count()) as p: res=list(p.map(cc,[cpp]+lib+core))
bad=[r for r in res if r[1]]
if bad:
    for r in bad[:6]: print(r[0],r[2][:2500])
    sys.exit(1)
o=[r[0] for r in res]; n=1+len(lib); a=common+'/core.a'
if os.path.exists(a): os.remove(a)
subprocess.run([X+'gcc-ar','cr',a]+o[n:],check=True)
elf=out+'/fw.elf'
r=subprocess.run([X+'g++',f'-Wl,--Map={out}/fw.map',f'-L{S}/lib',f'-L{S}/ld',f'-L{S}/dio_qspi','-Wl,--wrap=esp_panic_handler',f'@{S}/flags/ld_flags',f'@{S}/flags/ld_scripts','-Wl,--start-group']+o[:n]+[a,f'@{S}/flags/ld_libs','-Wl,--end-group','-Wl,-EL','-o',elf],capture_output=True,text=True)
if r.returncode: print(r.stderr[-3000:]); sys.exit(1)
subprocess.run([T+'/v/bin/esptool','--chip','esp32','elf2image','--flash-mode','dio','--flash-freq','40m','--flash-size','4MB','--elf-sha256-offset','0xb0','-o',out+'/app.bin',elf],check=True,stdout=subprocess.DEVNULL)
n=os.path.getsize(out+'/app.bin'); print('app.bin',n,'of 1310720 bytes,',1310720-n,'free')
E=[T+'/v/bin/esptool','--chip','esp32']; q=dict(check=True,stdout=subprocess.DEVNULL)
subprocess.run([sys.executable,C+'/tools/gen_esp32part.py','-q',C+'/tools/partitions/default.csv',out+'/partitions.bin'],**q)
subprocess.run(E+['elf2image','--flash-mode','dio','--flash-freq','40m','--flash-size','4MB','-o',out+'/bootloader.bin',S+'/bin/bootloader_dio_40m.elf'],**q)
subprocess.run(E+['merge-bin','-o',out+'/full.bin','--flash-mode','dio','--flash-freq','40m','--flash-size','4MB','0x1000',out+'/bootloader.bin','0x8000',out+'/partitions.bin','0xe000',C+'/tools/partitions/boot_app0.bin','0x10000',out+'/app.bin'],**q)
