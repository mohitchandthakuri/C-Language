#include<stdio.h>
#include<string.h>
void main(void)
{
    char s1[10]="mohit";
    char s2[10]="chand";
    int result=strcmp(s1,s2); //result may be 1,-1, or 0.

    printf("Strcmp function returns %d after comparing s1 and s2.",result);

}