; =====================================
; Stage 2 Bootloader - loader.asm
; =====================================

[BITS 16]
[ORG 0x8000]

start:
    cli
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00

    ; -----------------------------
    ; Print Stage 2 message
    ; -----------------------------
    mov si, msg_stage2
.print:
    lodsb
    or al, al
    jz load_kernel
    mov ah, 0x0E
    int 0x10
    jmp .print

; -----------------------------
; Load kernel from disk
; Kernel starts at sector 3
; Load to physical address 0x10000
; -----------------------------
load_kernel:
    mov ax, 0x1000      ; ES = 0x1000 → 0x10000
    mov es, ax
    xor bx, bx          ; offset = 0

    mov ah, 0x02        ; BIOS read sectors
    mov al, 64          ; <<< LOAD MORE SECTORS (IMPORTANT)
    mov ch, 0
    mov cl, 3           ; sector 3 = kernel start
    mov dh, 0
    mov dl, 0x00        ; floppy
    int 0x13

    jc disk_error

; -----------------------------
; Setup GDT
; -----------------------------
    cli
    lgdt [gdt_descriptor]

    mov eax, cr0
    or eax, 1
    mov cr0, eax
    jmp CODE_SEG:protected_mode

; =====================================
; Protected Mode (32-bit)
; =====================================
[BITS 32]
protected_mode:
    mov ax, DATA_SEG
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    mov esp, 0x90000

    ; -----------------------------
    ; DEBUG: prove PM works
    ; -----------------------------
    mov dword [0xB8000], 0x0F4B0F4B   ; displays "KK"

    ; -----------------------------
    ; Jump to kernel
    ; -----------------------------
    jmp 0x10000

; =====================================
; Disk error
; =====================================
disk_error:
    mov si, msg_disk_err
.err:
    lodsb
    or al, al
    jz $
    mov ah, 0x0E
    int 0x10
    jmp .err

; =====================================
; Messages
; =====================================
msg_stage2 db "Bootloader stage 2", 13, 10, 0
msg_disk_err db "Disk read error!", 0

; =====================================
; GDT
; =====================================
gdt_start:
    dq 0x0000000000000000
gdt_code:
    dq 0x00CF9A000000FFFF
gdt_data:
    dq 0x00CF92000000FFFF
gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start

CODE_SEG equ gdt_code - gdt_start
DATA_SEG equ gdt_data - gdt_start

