#include "functions.h"
#include "framebuffer.h"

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
    fb_clear();

    fb_set_color(YELLOW, BLUE);
    fb_write_string("=== Tiny OS - Worksheet 2 Part 1 ===\n");
    fb_set_color(LIGHT_GREY, BLACK);
    fb_write_string("Task 2 + Task 3 demo\n\n");

    fb_set_color(LIGHT_GREEN, BLACK);
    fb_write_string("--- Task 2: C functions ---\n");
    fb_set_color(WHITE, BLACK);

    fb_write_string("sum_of_three(1,2,3) = ");
    fb_write_dec(sum_of_three(1, 2, 3));
    fb_write_string("\n");

    fb_write_string("max_of_two(42,17)   = ");
    fb_write_dec(max_of_two(42, 17));
    fb_write_string("\n");

    fb_write_string("factorial(5)        = ");
    fb_write_dec(factorial(5));
    fb_write_string("\n");

    fb_write_string("gcd(48,18)          = ");
    fb_write_dec(gcd(48, 18));
    fb_write_string("\n");

    fb_write_string("fb_write_dec(-42)   = ");
    fb_write_dec(-42);
    fb_write_string("\n");

    fb_set_color(LIGHT_CYAN, BLACK);
    fb_move(60, 12);
    fb_write_string("HERE@60,12");

    fb_set_color(YELLOW, BLACK);
    fb_move(0, 23);
    fb_write_string("Tiny OS is alive!\n");

    return 0xCAFE;
}
