"""Check the Win64 machine type, entry, resources and actual DLL imports."""
import struct,sys
from pathlib import Path
b=Path(sys.argv[1]).read_bytes()
def u16(i): return struct.unpack_from('<H',b,i)[0]
def u32(i): return struct.unpack_from('<I',b,i)[0]
def u64(i): return struct.unpack_from('<Q',b,i)[0]
pe=u32(60)
assert b[:2]==b'MZ' and b[pe:pe+4]==b'PE\0\0' and u16(pe+4)==0x8664
opt=pe+24
assert u16(opt)==0x20b and u16(opt+68)==2 and u32(opt+16)!=0
print('PE32+ x64 GUI, %d bytes. Entry 0x%x. Reserved stack %d.'%(len(b),u32(opt+16),u64(opt+72)))
secs=[opt+u16(pe+20)+40*i for i in range(u16(pe+6))]
def rva(p):
    for s in secs:
        k=p-u32(s+12)
        if 0<=k<u32(s+16): return k+u32(s+20)
    raise ValueError(p)
imports=[]
i=rva(u32(opt+120))
while u32(i+12):
    o=rva(u32(i+12))
    imports.append(b[o:b.index(b'\0',o)].decode().lower())
    i+=20
print('DLL imports:',', '.join(imports))
assert set(imports)<={'kernel32.dll','user32.dll','winmm.dll','gdi32.dll','shell32.dll'}
base=rva(u32(opt+128))
def children(node):
    return [(u32(j),u32(j+4)) for j in range(node+16,node+16+(u16(node+12)+u16(node+14))*8,8)]
for key,entry in children(base):
    desc=entry
    while desc & 0x80000000: desc=children(base+(desc&0x7fffffff))[0][1]
    data=rva(u32(base+desc))
    if key==3: assert b[data:data+8]==b'\x89PNG\r\n\x1a\n'
    print('Resource',key,'bytes',u32(base+desc+4))
assert {3,14}.issubset(dict(children(base)))
