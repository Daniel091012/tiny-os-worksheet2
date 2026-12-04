global loader                   ; entry symbol, used by ENTRY() in link.ld

MAGIC_NUMBER equ 0x1BADB002     ; Multiboot magic: "I am a kernel"
FLAGS        equ 0x0            ; ask GRUB for no extra features
CHECKSUM     equ -(MAGIC_NUMBER + FLAGS)  ; magic + flags + checksum = 0

KERNEL_STACK_SIZE equ 4096

extern kmain                    ; defined in kmain.c

section .bss
align 4
kernel_stack:
    resb KERNEL_STACK_SIZE      ; 4 KB, uninitialised

section .text                   ; code section (no colon!)
align 4                         ; header must be 4-byte aligned
    dd MAGIC_NUMBER             ; Multiboot header, 12 bytes,
    dd FLAGS                    ; inside the first 8 KB of the file
    dd CHECKSUM

loader:                         ; GRUB jumps here
    mov esp, kernel_stack + KERNEL_STACK_SIZE   ; point ESP to end of stack
    call kmain                  ; jump to C entry point; result in eax
.loop:
    jmp .loop                   ; nothing else to do: loop forever
