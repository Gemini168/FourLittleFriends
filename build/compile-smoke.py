"""Start a specific build and check only windows owned by its new process."""
import ctypes as c
from ctypes import wintypes as w
from pathlib import Path
import subprocess, time, sys, struct
u=c.WinDLL('user32',use_last_error=True)
u.SetProcessDPIAware()
callback=c.WINFUNCTYPE(w.BOOL,w.HWND,w.LPARAM)
u.EnumWindows.argtypes=[callback,w.LPARAM]
u.GetClassNameW.argtypes=[w.HWND,w.LPWSTR,c.c_int]
u.GetWindowThreadProcessId.argtypes=[w.HWND,c.POINTER(w.DWORD)]
u.GetWindowRect.argtypes=[w.HWND,c.POINTER(w.RECT)]
u.GetWindowLongW.argtypes=[w.HWND,c.c_int]
u.PostMessageW.argtypes=[w.HWND,w.UINT,w.WPARAM,w.LPARAM]
u.IsWindowVisible.argtypes=[w.HWND]
u.IsHungAppWindow.argtypes=[w.HWND]
u.GetDC.argtypes=[w.HWND]
u.GetDC.restype=w.HDC
u.ReleaseDC.argtypes=[w.HWND,w.HDC]
g=c.WinDLL('gdi32')
g.GetDeviceCaps.argtypes=[w.HDC,c.c_int]
dc=u.GetDC(None)
print('Display',u.GetSystemMetrics(0),'x',u.GetSystemMetrics(1),'DPI',g.GetDeviceCaps(dc,88),'Hz',g.GetDeviceCaps(dc,116))
u.ReleaseDC(None,dc)
def owned_windows(pid):
    found={}
    @callback
    def visit(hwnd,lp):
        owner=w.DWORD()
        u.GetWindowThreadProcessId(hwnd,c.byref(owner))
        if owner.value==pid:
            cls=c.create_unicode_buffer(256)
            u.GetClassNameW(hwnd,cls,256)
            found[hwnd]=cls.value
        return True
    u.EnumWindows(visit,0)
    return found
app=Path(sys.argv[1]).resolve()
seconds=float(sys.argv[2]) if len(sys.argv)>2 else 4
# Don't trigger the single-instance handler of a running desktop pet, even
# when its own top-level window is hidden or owned by another login.
def embedded_marker(exe,marker):
    data=exe.read_bytes()
    p=data.index(marker.encode('utf-16le'))
    stop=p
    while stop+1<len(data) and data[stop:stop+2]!=b'\x00\x00':stop+=2
    return data[p:stop].decode('utf-16le')
mutex_name=embedded_marker(app,'Local\\SnowFriends.')
assert mutex_name.endswith('.v241'),'Wrong build. Expected v241.'
kernel=c.WinDLL('kernel32',use_last_error=True)
kernel.OpenMutexW.argtypes=[w.DWORD,w.BOOL,w.LPCWSTR]
kernel.OpenMutexW.restype=w.HANDLE
kernel.CloseHandle.argtypes=[w.HANDLE]
mutex=kernel.OpenMutexW(0x100000,False,mutex_name)
if mutex or c.get_last_error()!=2:
    if mutex:kernel.CloseHandle(mutex)
    raise RuntimeError('A copy may already be running. Startup test skipped.')
si=subprocess.STARTUPINFO()
si.dwFlags|=subprocess.STARTF_USESHOWWINDOW
si.wShowWindow=subprocess.SW_HIDE
p=subprocess.Popen([str(app)],cwd=app.parent,startupinfo=si,stdout=subprocess.PIPE)
start=time.perf_counter()
try:
    hwnd=None
    while time.perf_counter()-start<8 and p.poll() is None:
        wins=owned_windows(p.pid)
        hwnd=next((h for h,cls in wins.items() if cls.startswith('SnowFriends.Win64.')),None)
        if hwnd and u.IsWindowVisible(hwnd):break
        time.sleep(.05)
    if not hwnd:raise RuntimeError('Window missing, process code '+str(p.poll()))
    style=u.GetWindowLongW(hwnd,-20)&0xffffffff
    assert wins[hwnd].endswith('.v241')
    print('Startup %.3f s. Class %s. Extended style 0x%08x.'%(time.perf_counter()-start,wins[hwnd],style),flush=True)
    assert style&0x80000 and style&8, 'Missing layered/topmost'
    assert u.IsWindowVisible(hwnd)
    stamp=time.perf_counter()
    samples=[]
    while time.perf_counter()-stamp<seconds:
        r=w.RECT()
        assert p.poll() is None and not u.IsHungAppWindow(hwnd) and u.GetWindowRect(hwnd,c.byref(r))
        assert r.right>r.left and r.bottom>r.top
        samples.append((r.left,r.top,r.right-r.left,r.bottom-r.top))
        time.sleep(.05)
    print('Window bounds samples',len(samples),'distinct',len(set(samples)),'first',samples[0],'last',samples[-1])
    assert len(set(samples))>=3,'No motion detected'
finally:
    # WM_CLOSE only the process that this test created. Never target any existing copy.
    if p.poll() is None:
        for h,cls in owned_windows(p.pid).items():
            if cls.startswith('SnowFriends.Win64.') or cls=='#32770':
                u.PostMessageW(h,0x10,0,0)
        try: p.wait(timeout=3)
        except subprocess.TimeoutExpired:
            p.terminate();p.wait()
    print('Process exit',p.returncode)
assert p.returncode==0
data=p.stdout.read()
if app.name.lower()=='meter.exe':
    assert len(data)%48==0 and len(data)>0, 'No measurement packets. Check the meter build.'
    elapsed=sent=failures=0
    dances=[]
    for dur,n,errors,target,scene,sec in struct.iter_unpack('<6d',data):
        elapsed+=dur;sent+=n;failures+=errors
        if 17<=scene<=20 and (not dances or dances[-1]!=scene):dances.append(int(scene))
        print('At %.3fs, scene %d + %.3fs. %d Hz target, %.2f successful submissions/s, %d failed.'%
              (elapsed,scene,sec,target,n/dur,errors))
    print('Measured %.3fs, successful %d, mean %.2f/s, failed %d.'%
          (elapsed,sent,sent/elapsed,failures))
    assert failures==0 and sent>0
    if elapsed>=50:
        assert dances[:4]==[17,18,19,20],dances
        print('Verified four-dance sequence',dances[:4])
