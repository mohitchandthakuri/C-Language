#include<stdio.h>
#include<string.h>
int main()
{
    char string1[10];
    char string2[10]="KMC";
    strcpy(string1,string2);
    printf("The string copied in string1 is %s",string1);

    return 0;
}