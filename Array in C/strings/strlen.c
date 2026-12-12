#include<stdio.h>
#include<string.h>
int main()
{
    char name[6];
    printf("Enter any string: ");
    scanf("%s",&name);

    int length=strlen(name);
    printf("The length of your string is %d",length);

    return 0;
}