# Tiny OS – Worksheet 2 Part 1

Repo tách riêng từng Task để dễ trình bày và demo.

```
tiny-os-worksheet2/
├── task1/          ← OS nhỏ nhất (0xCAFEBABE)
├── task2/          ← Gọi C từ Assembly + hàm tự viết
├── task3/          ← Full Framebuffer API 2D
└── README.md
```

## Cách dùng khi thuyết trình

### Task 1
```bash
cd task1
mkdir -p iso/boot/grub
wget -O iso/boot/grub/stage2_eltorito https://littleosbook.github.io/files/stage2_eltorito
make && make run
```

### Task 2
```bash
cd ../task2
mkdir -p iso/boot/grub
cp ../task1/iso/boot/grub/stage2_eltorito iso/boot/grub/
make && make run
```

### Task 3
```bash
cd ../task3
mkdir -p iso/boot/grub
cp ../task1/iso/boot/grub/stage2_eltorito iso/boot/grub/
make && make run
```

## Thứ tự trình bày gợi ý
1. Mở `task1` → giải thích Multiboot → `make run` → chỉ EAX=cafebabe
2. Chuyển sang `task2` → giải thích stack + cdecl → `make run`
3. Chuyển sang `task3` → giải thích framebuffer → `make run` → chỉ chữ màu + HERE@60,12
