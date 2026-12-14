#include<stdio.h>
int main()
{
    int length=0;
    int i=0;
    char s[10];

    printf("Enter any string: ");
    scanf("%s",s);

    while(s[i]!='\0')
    {
        length++;
        i++;
    }

    printf("The length of given string is %d",length);
    
    return 0;
}