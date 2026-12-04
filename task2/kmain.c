#include "functions.h"

int kmain(void)
{
    int s = sum_of_three(1, 2, 3);   /* = 6 */
    int m = max_of_two(42, 17);      /* = 42 */
    int f = factorial(5);            /* = 120 = 0x78 */
    int g = gcd(48, 18);             /* = 6 */

    /* Kết quả cuối cùng nằm trong eax khi return.
       Có thể kiểm tra bằng logQ.txt hoặc monitor QEMU. */
    return s + m + f + g;            /* 6+42+120+6 = 174 = 0xAE */
}
