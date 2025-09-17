global inb
global outb

; u8 inb(u16 port)
inb:
    mov dx, di        ; port in di
    in al, dx         ; read from port
    movzx rax, al     ; zero-extend to rax
    ret

; void outb(u16 port, u8 value)
outb:
    mov dx, di        ; port in di
    mov al, sil       ; value in sil
    out dx, al        ; write to port
    ret