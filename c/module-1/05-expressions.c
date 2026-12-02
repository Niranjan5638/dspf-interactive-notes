/* 1.6  An expression produces a value; a statement performs an action. */
#include <stdio.h>

int main(void)
{
    int x = 5;

    int y = x * 2;        /* declaration with an initialising expression */
    x = x + 1;            /* an assignment statement                    */
    x += 1;               /* same effect, compound assignment           */

    printf("y = %d, x = %d\n", y, x);

    /* The classic side-effect trap: the order of evaluation is
       unspecified, so this statement's result is not defined. It is
       shown commented out precisely because it must not be written. */
    /* int bad = x++ + x++; */

    /* Sequencing an expression explicitly. */
    int i = 0;
    int value = (i = 10, i + 5);   /* comma operator: value is 15 */
    printf("i = %d, value = %d\n", i, value);

    return 0;
}
