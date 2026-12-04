# Hướng dẫn thuyết trình Worksheet 2 – Part 1 (Tiny OS)

Thời gian gợi ý: **7–9 phút**

---

## 1. Mở đầu (30–45 giây)

> “Em chào thầy/cô và các bạn.  
> Hôm nay em xin trình bày **Worksheet 2 – Part 1: Building a Tiny OS**.  
> Mục tiêu là xây dựng một hệ điều hành cực nhỏ, boot được bằng GRUB, chạy trên QEMU, và có thể in chữ màu sắc lên màn hình.”

---

## 2. Pipeline tổng quan (1 phút)

```
loader.asm + *.c
      ↓  (nasm / gcc)
   *.o
      ↓  (ld + link.ld)
 kernel.elf   ← nạp tại địa chỉ 1 MB
      ↓  (genisoimage)
   os.iso
      ↓
   QEMU + GRUB
```

**Điểm nhấn:** Mỗi bước đều có thể rebuild và kiểm tra ngay.

---

## 3. Task 1 – OS nhỏ nhất (1 phút)

- Multiboot header: `0x1BADB002`
- Checksum phải thỏa: `MAGIC + FLAGS + CHECKSUM = 0`
- GRUB nhảy vào nhãn `loader`

> “Task 1 chứng minh GRUB đã tìm thấy và chạy đúng code của chúng ta.”

---

## 4. Task 2 – Gọi C từ Assembly (1.5–2 phút)

**3 điểm quan trọng:**

1. **Stack** – 4 KB trong `.bss`, `esp` trỏ vào cuối, set trước `call`
2. **cdecl** – Push phải → trái, trả về trong `eax`, caller dọn stack
3. **Hàm tự viết** – `sum_of_three`, `max_of_two`, `factorial`, `gcd`

---

## 5. Task 3 – Framebuffer API 2D (2–2.5 phút)

**Công thức then chốt:**
```
cell = y × 80 + x
địa chỉ byte = 0xB8000 + 2 × cell
```

**Màu:** `attribute = (bg << 4) | (fg & 0x0F)`

Các hàm: `fb_clear`, `fb_set_color`, `fb_move`, `fb_write_char`, `fb_write_string`, `fb_write_dec`, `fb_write_hex`

**Demo live:** `make run` → chỉ vào chữ `HERE@60,12`

---

## 6. Kết luận (30–45 giây)

> “Chỉ với khoảng 200–300 dòng code, chúng ta đã có:  
> - Bootloader chuẩn Multiboot  
> - Gọi được hàm C  
> - In chữ màu sắc, di chuyển con trỏ, scroll màn hình  
>  
> Tuần sau (Part 2) chúng ta sẽ làm bàn phím (inb + ngắt).  
> Em xin cảm ơn thầy/cô và các bạn đã lắng nghe!”

---

**Chúc bạn thuyết trình tự tin và thành công!**
