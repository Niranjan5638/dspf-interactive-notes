/* 1.5  Operator precedence and associativity, made visible. */
#include <stdio.h>

int main(void)
{
    int a = 7, b = 2;

    printf("a / b        = %d   (integer division truncates)\n", a / b);
    printf("(float)a / b = %.2f (one operand promoted)\n", (float)a / b);
    printf("a %% b        = %d   (remainder)\n", a % b);

    /* * and / bind tighter than + and -; both groups are left to right. */
    printf("2 + 3 * 4    = %d\n", 2 + 3 * 4);
    printf("(2 + 3) * 4  = %d\n", (2 + 3) * 4);
    printf("20 / 2 * 5   = %d   (left to right, not 20/(2*5))\n", 20 / 2 * 5);

    /* Unary operators and casts. */
    printf("-a + b       = %d\n", -a + b);
    printf("sizeof(int)  = %zu\n", sizeof(int));

    return 0;
}
