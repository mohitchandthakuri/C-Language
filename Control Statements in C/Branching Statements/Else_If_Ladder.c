#include<stdio.h>
int main()
{

    int input;

    printf("Enter a number: ");
    scanf("%d",&input);

    if(input>0)
    {
        printf("Given integer is positive.");
    }
    else if(input<0)
    {
        printf("Given integer is negative.");
    }
    else
    {
        printf("Given integer is zero(0).");
    }

    return 0;
}