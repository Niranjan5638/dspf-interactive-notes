/* 1.8  Conditional control structures: if, else-if and switch. */
#include <stdio.h>

int main(void)
{
    int marks;

    printf("Enter marks out of 100: ");
    if (scanf("%d", &marks) != 1) {
        printf("Not a number.\n");
        return 1;
    }

    /* Order matters: test the strictest condition first. */
    if (marks >= 90)      printf("Grade A+\n");
    else if (marks >= 80) printf("Grade A\n");
    else if (marks >= 70) printf("Grade B\n");
    else if (marks >= 60) printf("Grade C\n");
    else if (marks >= 40) printf("Grade D\n");
    else                  printf("Grade F\n");

    /* switch works on integer and character values only. */
    switch (marks / 10) {
    case 10:
    case 9:  printf("Band: outstanding\n"); break;
    case 8:
    case 7:  printf("Band: good\n");        break;
    case 6:  printf("Band: average\n");     break;
    default: printf("Band: below average\n");
    }

    return 0;
}
