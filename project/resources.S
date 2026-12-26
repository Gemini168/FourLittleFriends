.section .rdata,"dr"
.balign 16
.globl pixels
pixels:
.incbin "build/pack.bin"
.balign 4
.globl icoStart
icoStart:
.incbin "build/icon.png"
.globl icoEnd
icoEnd:
// Explorer icon. Resource directory, two type nodes, two name nodes, then language descriptors.
.section .rsrc,"dr"
.balign 4
rrbase:
.long 0,0,0
.short 0,2
.long 3,0x80000000+ricon-rrbase
.long 14,0x80000000+rgroup-rrbase
ricon:
.long 0,0,0
.short 0,1
.long 1,0x80000000+licon-rrbase
rgroup:
.long 0,0,0
.short 0,1
.long 1,0x80000000+lgroup-rrbase
licon:
.long 0,0,0
.short 0,1
.long 0,dicon-rrbase
lgroup:
.long 0,0,0
.short 0,1
.long 0,dgroup-rrbase
dicon:
.rva icondata
.long iconend-icondata,0,0
dgroup:
.rva groupdata
.long 20,0,0
groupdata:
.short 0,1,1
.byte 64,64,0,0
.short 1,32
.long iconend-icondata
.short 1
icondata:
.incbin "build/icon.png"
iconend:
.balign 4
.section .rdata,"dr"
.balign 4
.globl danceA
danceA:
.incbin "build/music1.wav"
.balign 4
.globl danceB
danceB:
.incbin "build/music2.wav"
.balign 4
.globl danceC
danceC:
.incbin "build/music3.wav"
.balign 4
.globl danceD
danceD:
.incbin "build/music4.wav"
