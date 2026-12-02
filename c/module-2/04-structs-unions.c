/* 2.6-2.7  A structure groups fields; a union overlays them. */
#include <stdio.h>
#include <string.h>

struct Student {
    int   rollNo;
    char  name[24];
    float cgpa;
};

/* A union occupies the size of its largest member. */
union Number {
    int   i;
    float f;
    char  bytes[8];
};

int main(void)
{
    struct Student s;
    s.rollNo = 2026;
    strcpy(s.name, "Niranjan");
    s.cgpa = 8.75f;

    printf("student : %d %s %.2f\n", s.rollNo, s.name, s.cgpa);
    printf("sizeof  : %zu bytes\n", sizeof s);

    struct Student *sp = &s;
    printf("via ptr : %d %s\n", sp->rollNo, sp->name);   /* -> is (*sp). */

    union Number u;
    u.i = 65;
    printf("\nunion sizeof %zu, u.i = %d\n", sizeof u, u.i);
    printf("same bytes read as char: %c\n", u.bytes[0]);
    return 0;
}
