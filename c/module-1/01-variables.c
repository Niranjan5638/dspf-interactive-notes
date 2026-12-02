/* 1.2  Declaring variables: a name, a type, a value and a place in memory. */
#include <stdio.h>

int main(void)
{
    int   rollNo   = 2026;      /* an integer variable            */
    float cgpa     = 8.75f;     /* single precision real          */
    char  section  = 'B';       /* one character                  */
    const int MAX_CREDITS = 24; /* cannot be changed after init   */

    printf("rollNo     = %d\n", rollNo);
    printf("cgpa       = %.2f\n", cgpa);
    printf("section    = %c\n", section);
    printf("MAX_CREDITS= %d\n", MAX_CREDITS);

    rollNo = rollNo + 1;        /* a variable may be reassigned   */
    printf("rollNo + 1 = %d\n", rollNo);

    return 0;
}
