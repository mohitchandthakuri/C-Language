#include<stdio.h>
int fact(int x);
int main()
{
    int n;
    
    printf("Enter a positive integer: ");
    scanf("%d",&n);

    int result=fact(n);
    printf("The factorial of %d is %d",n,result);

    return 0;
}

int fact(int x)
{
    int fact=1;
    int i=0;

    for(i=1;i<=x;i++)
    {
        fact=fact*i;
    }

    return fact;
    
}