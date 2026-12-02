/* 2.5  A pointer holds an address; * reads through it, & takes one. */
#include <stdio.h>

int main(void)
{
    int  value = 42;
    int *p     = &value;      /* p holds the address of value */

    printf("value        = %d\n", value);
    printf("*p           = %d\n", *p);
    printf("p == &value  : %s\n", (p == &value) ? "yes" : "no");

    *p = 99;                  /* write through the pointer */
    printf("value now    = %d\n", value);

    int **pp = &p;            /* a pointer to a pointer */
    printf("**pp         = %d\n", **pp);

    int *nullPtr = NULL;      /* a null pointer points at nothing */
    printf("nullPtr is null: %s\n", nullPtr == NULL ? "yes" : "no");
    /* Dereferencing nullPtr here would be undefined behaviour. */

    return 0;
}
