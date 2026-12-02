/* 2.5  Pointer arithmetic moves in units of the pointed-to type. */
#include <stdio.h>

int main(void)
{
    int a[5] = {10, 20, 30, 40, 50};
    int *p = a;                 /* a decays to &a[0] */

    for (int i = 0; i < 5; i++)
        printf("p + %d points at %d\n", i, *(p + i));

    printf("\n(p + 3) - p       = %td elements\n", (p + 3) - p);
    printf("(char*)(p+3)-(char*)p = %td bytes\n",
           (char *)(p + 3) - (char *)p);

    p = p + 2;                  /* now points at a[2] */
    printf("after p = p + 2, *p = %d\n", *p);

    p = a + 4;
    while (p >= a) {            /* walk backwards */
        printf("%d ", *p);
        p--;
    }
    printf("\n");
    return 0;
}
