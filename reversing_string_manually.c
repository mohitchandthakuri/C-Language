#include<stdio.h>
#include<string.h>
int main()
{
    char string[6]="mohit";
    int i;
    int l=strlen(string);

    for(i=l-1;i>=0;i--)
    {
        printf("%c",string[i]);
    }


    return 0;
}