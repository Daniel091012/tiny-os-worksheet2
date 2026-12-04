#include "functions.h"

int sum_of_three(int a, int b, int c)
{
    return a + b + c;
}

int max_of_two(int a, int b)
{
    return (a > b) ? a : b;
}

int factorial(int n)
{
    if (n < 0)
        return -1;
    if (n == 0 || n == 1)
        return 1;
    int result = 1;
    for (int i = 2; i <= n; i++)
        result *= i;
    return result;
}

int gcd(int a, int b)
{
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}
