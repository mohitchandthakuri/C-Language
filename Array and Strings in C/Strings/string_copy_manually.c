#include<stdio.h>
int main()
{

    char s1[10];
    char s2[10];
    int i;

    printf("Enter any string: "); //mohit
    scanf("%s",s1);

    i=0;
    while(s1[i]!='\0')
    {
        s2[i]=s1[i];
        i++;
    }

    s2[i]='\0';

    printf("The string copied on s2 is %s",s2);

    return 0;
}