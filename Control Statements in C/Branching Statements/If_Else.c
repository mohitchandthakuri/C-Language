#include<stdio.h>
int main()
{

    int age;

    printf("Enter your age: ");
    scanf("%d",&age);

    if(age>=18)
    {
        printf("You are eligible for voter ID\n");
    }
    else
    {
        printf("You are not eligible for voter ID\n");
    }

    return 0;
}