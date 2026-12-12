#include<stdio.h>
void main(void)
{

    char name[100];

    printf("Enter a string: ");
    fgets(name, sizeof name, stdin);

    printf("%s",name);







}
