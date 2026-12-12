#include<stdio.h>
#include<string.h>
void main(void)
{
    char s1[10]="abce";
    char s2[10]="abcd";
    int result=strncmp(s1,s2,4);

    printf("Strcmp function returns %d after comparing s1 and s2.",result);

}