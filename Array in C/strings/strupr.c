#include<stdio.h>
#include<string.h>
void main()
{
    char string[10]="mohit";
    char string2[10]="MOHIT";
    
    printf("Uppercase string is %s",strupr(string));
    printf("\n");
    printf("Lowercase string is %s",strlwr(string2));

}