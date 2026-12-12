[BITS 16]
ORG 0x7C00

start:
    cli
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00

    ; -----------------------------
    ; Print Stage 1 message
    mov si, msg1
    call print_string

    ; -----------------------------
    ; Load Stage 2 loader at 0x8000
    mov bx, 0x8000
    mov dh, 0      ; head
    mov dl, 0      ; drive A:
    mov ch, 0      ; cylinder
    mov cl, 2      ; first sector after bootloader
    mov al, 1      ; number of sectors for Stage 2 loader
    call load_sectors

    ; Jump to Stage 2 loader
    jmp 0x8000

; -----------------------------
print_string:
    mov ah, 0x0E
.next_char:
    lodsb
    cmp al, 0
    je .done
    int 0x10
    jmp .next_char
.done:
    ret

; -----------------------------
; Load AL sectors at BX
load_sectors:
    pusha
.next:
    mov ah, 0x02
    int 0x13
    jc .err
    add bx, 512
    dec al
    jnz .next
    popa
    ret
.err:
    hlt
    jmp $

msg1 db 'Bootloader Stage 1',0

; Pad to 510 bytes and add boot signature
times 510-($-$$) db 0
dw 0xAA55

