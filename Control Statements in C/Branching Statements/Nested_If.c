#include<stdio.h>
int main()
{
    int a,b,c;

    printf("Enter three numbers: ");
    scanf("%d%d%d",&a, &b, &c);

    if(a>b) //a>b
    {
        if(a>c)
        {
            printf("a is the largest number.");
        }
        else //a<c
        {
            printf("C is the largest number.");
        }

    }
    else //a<b || b>a
    {
        if(b>c) //b>c
        {
            printf("b is the largest number");
        }
        else //b<c
        {
            printf("c is the largest number.");
        }

    }

    return 0;
}