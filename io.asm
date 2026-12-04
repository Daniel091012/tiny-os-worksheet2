global outb
global inb

; outb(port, data)
; [esp+8] data  [esp+4] port
outb:
    mov al, [esp + 8]
    mov dx, [esp + 4]
    out dx, al
    ret

; inb(port) -> al
; [esp+4] port
inb:
    mov dx, [esp + 4]
    in  al, dx
    ret
