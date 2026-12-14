#include<stdio.h>
#include<string.h>
void main()
{
    char string1[10]="mohit";
    char string2[10]="MOHIT";
    char uppered_string[15];
    char lowered_string[15];

    
    strcpy(uppered_string,strupr(string1));
    strcpy(lowered_string,strlwr(string2));



 
    printf("After changing\n");
    printf("String1=%s\t String2: %s\n",uppered_string,lowered_string);


}