#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

void fb_clear(void);
void fb_set_color(unsigned char fg, unsigned char bg);
void fb_move(unsigned int x, unsigned int y);
void fb_write_char(char c);
void fb_write_string(const char *s);
void fb_write_dec(int n);
void fb_write_hex(unsigned int n);

#endif
