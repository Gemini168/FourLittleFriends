# Bridge native GNU assembly to the COFF assembler shipped in LLVM.
import sys,re,ctypes as ct
L=ct.CDLL('libLLVM.so.19.1')
P,S,I=ct.c_void_p,ct.c_char_p,ct.c_int
def call(name,r,argt,*args):
 f=getattr(L,"LLVM"+name)
 f.restype=r
 f.argtypes=argt
 return f(*args)
for n in ('TargetInfo','Target','TargetMC','AsmPrinter','AsmParser'):
 call('InitializeX86'+n,None,[])
src=open(sys.argv[1]).read()
lines=[]
uninit=[]
for ln in src.splitlines():
 ln=ln.strip()
 if not ln or ln.startswith(('.type','.size','.file','.ident','.hidden','.local','.section\t.note','.section\t.debug','.cfi_')):continue
 if ln.startswith('.section'):
  section=ln.split()[1].split(',')[0]
  if section.startswith('.rodata') or section.startswith('.data.rel.ro'):
   ln='.section .rdata,"dr"'
  elif section.startswith('.data'):
   ln='.data'
  elif section.startswith('.bss'):
   ln='.bss'
 if ln.startswith('.string\t'):ln=ln.replace('.string\t','.asciz\t')
 if ln.startswith('.value'):ln=ln.replace('.value','.short')
 if ln.startswith('.align'):ln=ln.replace('.align','.balign')
 if ln.startswith('.comm'):
  # GNU PE ld may pack COFF commons without preserving the requested
  # alignment. Emit explicit BSS offsets for our single translation unit.
  name,count,alignment=ln.split(None,1)[1].split(',')
  uninit.extend(['.balign '+str(max(16,int(alignment))),'.globl '+name,name+':','.zero '+count])
  continue
 ln=ln.replace('@PLT','')
 lines.append(ln)
if uninit:lines.extend(['.bss']+uninit)
src='\n'.join(lines)+'\n'
open(sys.argv[2]+'.asm','w').write(src)
target=b'x86_64-pc-windows-msvc'
ctx=call('ContextCreate',P,[])
m=call('ModuleCreateWithNameInContext',P,[S,P],b'friends',ctx)
call('SetTarget',None,[P,S],m,target)
call('SetModuleInlineAsm2',None,[P,S,ct.c_size_t],m,src.encode(),len(src.encode()))
tar=P(); msg=S()
ret=call('GetTargetFromTriple',I,[S,P,P],target,ct.byref(tar),ct.byref(msg))
if ret:sys.exit(msg.value)
tm=call('CreateTargetMachine',P,[P,S,S,S,I,I,I],tar,target,b'x86-64',b'',2,0,0)
ret=call('TargetMachineEmitToFile',I,[P,P,S,I,P],tm,m,sys.argv[2].encode(),1,ct.byref(msg))
if ret:sys.exit(msg.value)
