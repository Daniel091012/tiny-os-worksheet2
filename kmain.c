#include "functions.h"
#include "framebuffer.h"

/* VGA colour constants (low nibble = foreground) */
#define BLACK        0
#define BLUE         1
#define GREEN        2
#define CYAN         3
#define RED          4
#define MAGENTA      5
#define BROWN        6
#define LIGHT_GREY   7
#define DARK_GREY    8
#define LIGHT_BLUE   9
#define LIGHT_GREEN  10
#define LIGHT_CYAN   11
#define LIGHT_RED    12
#define LIGHT_MAGENTA 13
#define YELLOW       14
#define WHITE        15

int kmain(void)
{
    int s, m, f, g;

    fb_clear();

    /* Title */
    fb_set_color(YELLOW, BLUE);
    fb_write_string("=== Tiny OS - Worksheet 2 Part 1 ===\n");
    fb_set_color(LIGHT_GREY, BLACK);
    fb_write_string("Task 2 + Task 3 demo\n\n");

    /* ----- Task 2 results ----- */
    fb_set_color(LIGHT_GREEN, BLACK);
    fb_write_string("--- Task 2: C functions ---\n");
    fb_set_color(WHITE, BLACK);

    s = sum_of_three(1, 2, 3);
    fb_write_string("sum_of_three(1,2,3) = ");
    fb_write_dec(s);
    fb_write_string("  (hex ");
    fb_write_hex((unsigned int)s);
    fb_write_string(")\n");

    m = max_of_two(42, 17);
    fb_write_string("max_of_two(42,17)   = ");
    fb_write_dec(m);
    fb_write_char('\n');

    f = factorial(5);
    fb_write_string("factorial(5)        = ");
    fb_write_dec(f);
    fb_write_string("  (hex ");
    fb_write_hex((unsigned int)f);
    fb_write_string(")\n");

    g = gcd(48, 18);
    fb_write_string("gcd(48,18)          = ");
    fb_write_dec(g);
    fb_write_char('\n');

    /* Negative number test */
    fb_write_string("fb_write_dec(-42)   = ");
    fb_write_dec(-42);
    fb_write_char('\n');

    fb_write_string("fb_write_dec(0)     = ");
    fb_write_dec(0);
    fb_write_char('\n');

    /* ----- Prove fb_move ----- */
    fb_set_color(LIGHT_CYAN, BLACK);
    fb_move(60, 12);
    fb_write_string("HERE@60,12");

    /* More info at bottom */
    fb_set_color(LIGHT_MAGENTA, BLACK);
    fb_move(0, 20);
    fb_write_string("Cursor should sit after the last printed char.\n");
    fb_write_string("Colours changed between sections.\n");
    fb_write_string("Scrolling works (try printing >25 lines).\n");

    fb_set_color(YELLOW, BLACK);
    fb_move(0, 23);
    fb_write_string("Tiny OS is alive!  Returning 0xCAFE from kmain.\n");

    /* Return a recognizable value that can be checked in EAX if needed */
    return 0xCAFE;
}
