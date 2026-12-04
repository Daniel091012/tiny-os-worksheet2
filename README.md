# Worksheet 2 – Part 1: Building a Tiny OS

**Companion to Week 6 lecture "Booting Process with Tiny OS Development"**

This repository contains a complete, working implementation of Tasks 1–3.

## Project structure

```
tinyos/
├── loader.asm          # Multiboot header + stack setup + call to kmain
├── link.ld             # Linker script – kernel loaded at 1 MB
├── Makefile            # Build & run targets
├── functions.h / .c    # Task 2: sum_of_three + 3 extra functions
├── framebuffer.h / .c  # Task 3: full 2D framebuffer API
├── io.asm / io.h       # outb / inb for VGA cursor
├── kmain.c             # C entry point – demo of all features
├── iso/boot/grub/
│   ├── menu.lst
│   └── stage2_eltorito # download once (see below)
└── os.iso              # Generated bootable image
```

## Quick start (WSL Ubuntu / Linux)

```bash
# Install toolchain (once)
sudo apt update
sudo apt install -y build-essential nasm genisoimage qemu-system-x86

# Clone
git clone https://github.com/Daniel091012/tiny-os-worksheet2.git
cd tiny-os-worksheet2

# Download GRUB Legacy stage2 (required once)
mkdir -p iso/boot/grub
wget -O iso/boot/grub/stage2_eltorito https://littleosbook.github.io/files/stage2_eltorito

# Build & run
make
make run          # terminal (curses)
# or
make run-window   # normal window (WSLg)
```

**Stop QEMU:** `pkill qemu-system-i386` or type `quit` in the monitor.

## What each Task does

### Task 1 – Smallest OS
- Multiboot header (`0x1BADB002`)
- Infinite loop after setting up the environment
- Proof that GRUB loaded our code

### Task 2 – Calling C from assembly
- Reserve 4 KB stack in `.bss`
- Set `esp` before first `call`
- `sum_of_three(1,2,3)` + three extra functions:
  - `max_of_two`
  - `factorial`
  - `gcd` (Euclidean algorithm)
- No libc – pure freestanding C

### Task 3 – 2D Framebuffer API
| Function              | Description                              |
|-----------------------|------------------------------------------|
| `fb_clear()`          | Clear screen, cursor → (0,0)             |
| `fb_set_color(fg,bg)` | Set colour for subsequent writes         |
| `fb_move(x,y)`        | Move cursor to column x, row y           |
| `fb_write_char(c)`    | Write one character (handles `\n`, wrap, scroll) |
| `fb_write_string(s)`  | Write null-terminated string             |
| `fb_write_dec(n)`     | Signed decimal (handles negative & 0)    |
| `fb_write_hex(n)`     | Hexadecimal with `0x` prefix             |

Demo in `kmain.c` prints all Task 2 results with colours, places a marker at (60,12), and shows scrolling/cursor behaviour.

## Expected visual result

- Yellow title on blue background
- Green section header
- White results with decimal + hex
- Cyan marker “HERE@60,12” at column 60, row 12
- Magenta help text near the bottom
- Yellow final message

## Troubleshooting

| Symptom                       | Fix                                              |
|-------------------------------|--------------------------------------------------|
| `-curses: invalid option`     | Use `-display curses` (QEMU 8+)                  |
| GRUB Error 13                 | Check Multiboot header + checksum                |
| `missing separator`           | Makefile recipe lines must start with a real TAB |
| QEMU reboots in a loop        | Stack (`esp`) not set before `call`              |
| Colours look swapped          | Attribute is `(bg << 4) \| fg`                   |

---
**Author:** Quan VU  
**Course:** Operating Systems – Week 6 Workshop
