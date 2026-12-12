[BITS 32]
global kentry
extern kmain

section .text
kentry:
    call kmain
.halt:
    cli
    hlt
    jmp .halt

