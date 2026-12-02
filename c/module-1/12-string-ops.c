/* 1.13  A string is a character array ending in '\0'. */
#include <stdio.h>
#include <string.h>

int main(void)
{
    char name[20] = "Niranjan";     /* 8 letters + terminator = 9 bytes */
    char copy[20];

    printf("name          : %s\n", name);
    printf("length        : %zu\n", strlen(name));
    printf("bytes used    : %zu (including '\\0')\n", strlen(name) + 1);
    printf("capacity      : %zu\n", sizeof name);

    strcpy(copy, name);
    strcat(copy, " Rao");
    printf("after concat  : %s\n", copy);

    /* Character by character, showing the terminator. */
    printf("codes         : ");
    for (size_t i = 0; i <= strlen(name); i++)
        printf("%d ", name[i]);
    printf("\n");

    /* Reading a string: %19s leaves room for the terminator. */
    char city[20];
    printf("\nName a city: ");
    if (scanf("%19s", city) == 1)
        printf("You named %s (%zu characters).\n", city, strlen(city));

    return 0;
}
