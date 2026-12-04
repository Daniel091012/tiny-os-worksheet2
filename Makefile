AS      = nasm
ASFLAGS = -f elf32
CC      = gcc
CFLAGS  = -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector \
          -fno-pie -nostartfiles -nodefaultlibs -Wall -Wextra -Werror -c
LDFLAGS = -T link.ld -melf_i386 -z noexecstack

OBJECTS = loader.o kmain.o functions.o framebuffer.o io.o

all: os.iso

%.o: %.c
	$(CC) $(CFLAGS) $< -o $@

%.o: %.asm
	$(AS) $(ASFLAGS) $< -o $@

kernel.elf: $(OBJECTS) link.ld
	ld $(LDFLAGS) $(OBJECTS) -o kernel.elf

os.iso: kernel.elf iso/boot/grub/menu.lst
	cp kernel.elf iso/boot/kernel.elf
	genisoimage -R -b boot/grub/stage2_eltorito \
		-no-emul-boot -boot-load-size 4 -A os \
		-input-charset utf8 -quiet -boot-info-table \
		-o os.iso iso

run: os.iso
	qemu-system-i386 -display curses -monitor telnet::49152,server,nowait \
		-serial mon:stdio -boot d -cdrom os.iso -m 32 -d cpu -D logQ.txt

run-window:
	qemu-system-i386 -cdrom os.iso -monitor stdio -m 32

clean:
	rm -f *.o kernel.elf os.iso iso/boot/kernel.elf logQ.txt

.PHONY: all run run-window clean
