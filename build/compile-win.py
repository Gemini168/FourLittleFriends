"""Build the freestanding x64 desktop pet and optional Windows diagnostics.

From the project root after generating assets, run
    python build/compile-win.py . desktop
    python build/compile-win.py . check testWin motiontest video meter
    python build/compile-smoke.py output/win64/meter.exe 51
Install ziglang==0.13.0 with pip, set ZIG_EXE, or put zig.exe on PATH.
The optional meter program counts successful presentation calls in a separate
build. It is not part of the release executable.
"""
from pathlib import Path
from importlib.util import find_spec
import subprocess, os, sys, shutil, hashlib, mmap, re

root=Path(__file__).resolve().parent
proj=Path(sys.argv[1] if len(sys.argv)>1 else root.parent).resolve()
assert (proj/'project/desktop.c').exists()
standalone=root.name=='build'
dest=proj/'output/win64' if standalone else root/('compile-'+proj.name)
dest.mkdir(parents=True,exist_ok=True)
tool=dest/'toolchain' if standalone else root/'toolchain'
pkg=find_spec('ziglang')
candidates=[os.environ.get('ZIG_EXE'),tool/'zigcopy/zig.exe',tool/'ziglang/zig.exe',
            Path(pkg.origin).parent/'zig.exe' if pkg and pkg.origin else None,shutil.which('zig.exe')]
zig=next((Path(p).resolve() for p in candidates if p and os.path.isfile(p)),None)
if not zig: raise SystemExit('Install ziglang==0.13.0 or set ZIG_EXE to the path of zig.exe')
os.environ.update(ZIG_GLOBAL_CACHE_DIR=str(tool/'global-cache'),ZIG_LOCAL_CACHE_DIR=str(tool/'local-cache'))
def run(*args):
    print(' '.join(str(a) for a in args),flush=True)
    subprocess.run(args,cwd=proj,check=True)
def cc(*args):
    run(zig,'cc','-target','x86_64-windows-gnu','-O2','-fno-strict-aliasing','-Iproject',*args)
def embed(name,assembly):
    # LLVM's assembler reads .incbin after dependency discovery. Include the
    # complete byte content in both the source path and the assembled object.
    files=[proj/p for p in re.findall(r'^\s*\.incbin\s+"([^"]+)"',assembly,re.M)]
    if not files:raise RuntimeError('No .incbin inputs in '+name)
    key=hashlib.sha256(assembly.encode())
    size=0
    for f in files:
        n=f.stat().st_size
        size+=n
        key.update(n.to_bytes(8,'little'))
        with f.open('rb') as stream:
            for block in iter(lambda:stream.read(1048576),b''):key.update(block)
    digest=key.hexdigest()
    src=dest/(name+'-'+digest+'.S')
    marker='FLF-'+digest
    src.write_text(assembly+'\n.section .rdata,"dr"\n.ascii "'+marker+'"\n',encoding='utf8')
    obj=dest/(name+'.obj')
    cc('-c',src,'-o',obj)
    if not size<=obj.stat().st_size<size+65536:
        raise RuntimeError('Unexpected size for '+str(obj)+', expected '+str(size)+' bytes of assets')
    with obj.open('rb') as f,mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ) as blob:
        if blob.find(marker.encode())<0:raise RuntimeError('Stale object '+str(obj))
        for path in set(files):
            data=path.read_bytes()
            start=0
            for _ in range(files.count(path)):
                loc=blob.find(data,start)
                if loc<0:raise RuntimeError('Missing or stale .incbin payload '+str(path))
                start=loc+len(data)
    print(name,'verified',size,'embedded bytes, SHA256',digest,flush=True)
    return obj
def link_desktop(meter=False):
    # Use the project's import declarations, not a second copy of its API list.
    # lld-link uses the freestanding C entry directly, with no MinGW TLS startup.
    music=(proj/'build/music.h').read_text(encoding='utf8')
    if 'wavData[4]' not in music:
        raise SystemExit('Rebuild 2.4.1 assets with node project/pack.cjs first.')
    resources=(proj/'project/resources.S').read_text(encoding='utf8')
    embed('resources',resources)
    (dest/'project').mkdir(exist_ok=True)
    (dest/'build').mkdir(exist_ok=True)
    shutil.copyfile(proj/'project/winapi.h',dest/'project/winapi.h')
    subprocess.run(['node',proj/'build/imports.cjs'],cwd=dest,check=True)
    if meter:
        with (dest/'build/kernel32.def').open('a',encoding='ascii') as f:
            f.write('GetStdHandle\nWriteFile\n')
    libs=[]
    for name in ('kernel32','user32','gdi32','shell32','winmm'):
        spec=dest/'build'/(name+'.def')
        lib=spec.with_suffix('.lib')
        run(zig,'dlltool','-m','i386:x86-64','-d',spec,'-l',lib)
        libs.append(lib)
    exe='meter.exe' if meter else 'FourFriends.exe'
    obj='meter.obj' if meter else 'desktop.obj'
    run(zig,'lld-link','/nodefaultlib','/entry:start','/stack:2097152,65536','/subsystem:windows,6.01',
        '/dynamicbase','/highentropyva','/nxcompat','/opt:ref','/out:'+str(dest/exe),
        dest/obj,dest/'resources.obj',*libs)
    # Check the linked PE as well as the object. A silent build has four
    # tiny placeholders and may not import winmm at all.
    with (dest/exe).open('rb') as f,mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ) as binary:
        if binary.find((proj/'build/pack.bin').read_bytes())<0:
            raise RuntimeError('Stale atlas in '+exe)
        if 'HAVE_TRACKS 1' in music:
            for i in range(1,5):
                track=(proj/f'build/music{i}.wav').read_bytes()
                if len(track)<44 or binary.find(track)<0:
                    raise RuntimeError(f'Missing track {i} in {exe}')
            print('Verified all four local audio tracks in '+exe)
def pixels():
    return embed('pixels','.section .rdata,"dr"\n.balign 16\n.globl pixels\npixels:\n.incbin "build/pack.bin"\n')
for target in sys.argv[2:] or ['desktop']:
    if target=='link':
        link_desktop()
    elif target in ('desktop','meter'):
        source=root/'compile-meter.c' if target=='meter' else 'project/desktop.c'
        cc('-ffreestanding','-fno-stack-protector','-fno-builtin','-c',source,'-o',dest/(target+'.obj'))
        link_desktop(target=='meter')
    elif target=='video':
        cc(root/'compile-video.c',pixels(),'-o',dest/'video.exe')
    elif target=='check':
        cc('build/check.c','-o',dest/'check.exe')
    elif target=='testWin':
        # The MinGW runtime itself imports some of the functions mocked here.
        # Keep all the test doubles in a separate namespace.
        import re
        api=(proj/'project/winapi.h').read_text(encoding='utf8')
        mocks=['-D'+s+'=Fake_'+s for s in re.findall(r'^extern\s+\w+\s+(\w+)\(',api,re.M)]
        cc(*mocks,'build/testWin.c',pixels(),'-o',dest/'testWin.exe')
    elif target=='motiontest':
        # CRTs without the POSIX monotonic clock use the desktop's QPC timer.
        clock=dest/'clock-win.h'
        clock.write_text('''#include <time.h>
#ifndef CLOCK_MONOTONIC
#define CLOCK_MONOTONIC 1
extern int QueryPerformanceCounter(long long*);
extern int QueryPerformanceFrequency(long long*);
static int clock_gettime(int id,struct timespec* ts){
    static long long hz;
    long long tick;
    if(!hz)QueryPerformanceFrequency(&hz);
    QueryPerformanceCounter(&tick);
    ts->tv_sec=tick/hz;
    ts->tv_nsec=(long)((tick%hz)*1000000000LL/hz);
    return 0;
}
#endif
''',encoding='ascii')
        cc('-include',clock,'build/motiontest.c',pixels(),'-o',dest/'motiontest.exe')
    else:
        cc('build/'+target+'.c',pixels(),'-o',dest/(target+'.exe'))
