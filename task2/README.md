# Task 2 – Calling C from Assembly

Mục tiêu: set stack, gọi hàm C từ assembly, viết ít nhất 2 hàm tự chọn.

## Files mới so với Task 1
- `loader.asm` – thêm stack + `call kmain`
- `functions.h` / `functions.c` – các hàm C
- `kmain.c` – entry point C

## Các hàm đã viết
| Hàm | Ý nghĩa | Kết quả ví dụ |
|-----|---------|---------------|
| `sum_of_three(1,2,3)` | Bắt buộc | 6 |
| `max_of_two(42,17)` | Tự chọn | 42 |
| `factorial(5)` | Tự chọn | 120 (0x78) |
| `gcd(48,18)` | Tự chọn | 6 |

## Cách chạy

```bash
mkdir -p iso/boot/grub
wget -O iso/boot/grub/stage2_eltorito https://littleosbook.github.io/files/stage2_eltorito

make
make run
```

## Kiểm tra

```bash
pkill qemu-system-i386
# Kết quả return của kmain = 174 = 0xAE
grep -i "EAX=000000ae" logQ.txt
```

## Điểm quan trọng khi thuyết trình
1. Stack phải set **trước** `call`
2. Stack x86 mọc **xuống dưới** → `esp` trỏ vào cuối vùng nhớ
3. cdecl: push phải → trái, caller dọn stack
4. Không có libc
