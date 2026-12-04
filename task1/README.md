# Task 1 – The smallest OS

Mục tiêu: chứng minh GRUB load được code của mình bằng cách ghi `0xCAFEBABE` vào `eax`.

## Files
- `loader.asm` – Multiboot header + `mov eax, 0xCAFEBABE` + vòng lặp
- `link.ld` – load kernel tại 1 MB
- `Makefile`
- `iso/boot/grub/menu.lst`

## Cách chạy

```bash
mkdir -p iso/boot/grub
wget -O iso/boot/grub/stage2_eltorito https://littleosbook.github.io/files/stage2_eltorito

make
make run
```

## Kiểm tra thành công

```bash
pkill qemu-system-i386
grep -i -m1 cafebabe logQ.txt
# Kỳ vọng: EAX=cafebabe
```

## Điểm quan trọng khi thuyết trình
- Magic: `0x1BADB002`
- Checksum: `-(MAGIC + FLAGS)`
- `section .text` **không** có dấu `:`
- ENTRY(loader) trong link.ld
