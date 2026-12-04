# Task 3 – 2D Framebuffer API

Mục tiêu: in chữ, số, màu sắc, di chuyển con trỏ trên màn hình VGA text mode.

## Files mới so với Task 2
- `io.asm` / `io.h` – outb / inb để điều khiển cursor phần cứng
- `framebuffer.h` / `framebuffer.c` – API 2D đầy đủ
- `kmain.c` – demo in ra màn hình

## API đã implement

| Hàm | Mô tả |
|-----|-------|
| `fb_clear()` | Xóa màn hình, cursor về (0,0) |
| `fb_set_color(fg, bg)` | Đặt màu |
| `fb_move(x, y)` | Di chuyển cursor |
| `fb_write_char(c)` | Ghi 1 ký tự (xử lý \\n, wrap, scroll) |
| `fb_write_string(s)` | Ghi chuỗi |
| `fb_write_dec(n)` | Số thập phân có dấu |
| `fb_write_hex(n)` | Số hex 0xXXXXXXXX |

## Công thức quan trọng
```
cell = y * 80 + x
addr = 0xB8000 + 2 * cell
attribute = (bg << 4) | (fg & 0x0F)
```

## Cách chạy

```bash
mkdir -p iso/boot/grub
wget -O iso/boot/grub/stage2_eltorito https://littleosbook.github.io/files/stage2_eltorito

make
make run
```

## Khi thuyết trình cần chỉ
- Tiêu đề màu vàng trên nền xanh
- Kết quả các hàm Task 2 in ra màn hình
- Chữ **HERE@60,12** nằm đúng cột 60, hàng 12
