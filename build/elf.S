.section .rodata
.balign 16
.global pixels
pixels:
.incbin "build/pack.bin"
.section .note.GNU-stack,"",@progbits
