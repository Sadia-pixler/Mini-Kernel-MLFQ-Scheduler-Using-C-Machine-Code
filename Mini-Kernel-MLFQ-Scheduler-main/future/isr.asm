BITS 32
global timer_handler_isr
extern timer_handler_c

section .text
timer_handler_isr:
    pusha
    call timer_handler_c
    popa
    iret

