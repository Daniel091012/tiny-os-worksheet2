#include "framebuffer.h"
#include "io.h"

#define FB_WIDTH   80
#define FB_HEIGHT  25
#define FB_CELLS   (FB_WIDTH * FB_HEIGHT)
#define FB_BASE    0xB8000

static volatile char *fb = (char *) FB_BASE;
static unsigned char colour = 0x07;
static unsigned int cursor_x = 0;
static unsigned int cursor_y = 0;

static void fb_move_cursor(unsigned int pos)
{
    outb(0x3D4, 14);
    outb(0x3D5, (unsigned char)((pos >> 8) & 0xFF));
    outb(0x3D4, 15);
    outb(0x3D5, (unsigned char)(pos & 0xFF));
}

static void write_cell(unsigned int cell, char c, unsigned char attr)
{
    fb[cell * 2]     = c;
    fb[cell * 2 + 1] = (char)attr;
}

static void scroll(void)
{
    for (unsigned int i = 0; i < (FB_HEIGHT - 1) * FB_WIDTH; i++) {
        fb[i * 2]     = fb[(i + FB_WIDTH) * 2];
        fb[i * 2 + 1] = fb[(i + FB_WIDTH) * 2 + 1];
    }
    for (unsigned int i = (FB_HEIGHT - 1) * FB_WIDTH; i < FB_CELLS; i++)
        write_cell(i, ' ', colour);
}

void fb_clear(void)
{
    for (unsigned int i = 0; i < FB_CELLS; i++)
        write_cell(i, ' ', colour);
    cursor_x = 0;
    cursor_y = 0;
    fb_move_cursor(0);
}

void fb_set_color(unsigned char fg, unsigned char bg)
{
    colour = (unsigned char)((bg << 4) | (fg & 0x0F));
}

void fb_move(unsigned int x, unsigned int y)
{
    if (x >= FB_WIDTH)  x = FB_WIDTH - 1;
    if (y >= FB_HEIGHT) y = FB_HEIGHT - 1;
    cursor_x = x;
    cursor_y = y;
    fb_move_cursor(y * FB_WIDTH + x);
}

void fb_write_char(char c)
{
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
    } else {
        write_cell(cursor_y * FB_WIDTH + cursor_x, c, colour);
        cursor_x++;
        if (cursor_x == FB_WIDTH) {
            cursor_x = 0;
            cursor_y++;
        }
    }
    if (cursor_y == FB_HEIGHT) {
        scroll();
        cursor_y = FB_HEIGHT - 1;
    }
    fb_move_cursor(cursor_y * FB_WIDTH + cursor_x);
}

void fb_write_string(const char *s)
{
    while (*s)
        fb_write_char(*s++);
}

void fb_write_dec(int n)
{
    char buf[12];
    int i = 0;
    unsigned int u;

    if (n < 0) {
        fb_write_char('-');
        u = (unsigned int)(-(n + 1)) + 1;
    } else {
        u = (unsigned int)n;
    }

    if (u == 0) {
        fb_write_char('0');
        return;
    }

    while (u > 0) {
        buf[i++] = (char)('0' + (u % 10));
        u /= 10;
    }
    while (i > 0)
        fb_write_char(buf[--i]);
}

void fb_write_hex(unsigned int n)
{
    const char *hex = "0123456789ABCDEF";
    fb_write_string("0x");
    for (int shift = 28; shift >= 0; shift -= 4)
        fb_write_char(hex[(n >> shift) & 0xF]);
}
