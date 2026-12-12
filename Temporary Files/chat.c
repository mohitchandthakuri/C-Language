#include <stdio.h>

int main(void)
{
    char first[100];
    char second[100];
    int i = 0;

    printf("Enter the first string: ");
    if (fgets(first, sizeof first, stdin) == NULL) {
        return 1;
    }

    printf("Enter the second string: ");
    if (fgets(second, sizeof second, stdin) == NULL) {
        return 1;
    }

    while (first[i] != '\0' && first[i] != '\n') {
        i++;
    }
    first[i] = '\0';

    i = 0;
    while (second[i] != '\0' && second[i] != '\n') {
        i++;
    }
    second[i] = '\0';

    i = 0;
    while (first[i] != '\0' && second[i] != '\0' &&
           first[i] == second[i]) {
        i++;
    }

    if (first[i] == second[i]) {
        printf("The strings are equal.\n");
    } else {
        printf("The strings are not equal.\n");
    }

    return 0;
}