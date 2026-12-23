#include<stdio.h>
int palin(int x);
int main()
{
    int n;

    printf("Enter a number: ");
    scanf("%d",&n);

    int reverse=palin(n);

    if(n==reverse)
    {
        printf("%d is a palindrome number.\n",n);
    }else
    {
        printf("%d is not a palindrome number.\n",n);
    }

    return 0;
}

int palin(int x)
{
    //x=n

    int reverse=0;
    int rem=0;
    
    while(x>=1)
    {
        rem=x%10;
        reverse=reverse*10+rem;
        x=x/10;
    }

    return reverse;

}