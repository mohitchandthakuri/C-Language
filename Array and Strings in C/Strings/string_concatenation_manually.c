#include<stdio.h>
int main()
{
    char s1[10];
    char s2[10];
    char s3[20];
    int i=0;
    int j=0;
    
    printf("Enter first string: ");
    scanf("%s",s1);

    printf("Enter second string: ");
    scanf("%s",s2);

    while(s1[i]!='\0')
    {
        s3[i]=s1[i];
        i++;
    }

    while(s2[j]!='\0')
    {
        s3[i]=s2[j];
        i++;
        j++;
    }

    s3[i]='\0';
    printf("%s",s3);    

    return 0;
}