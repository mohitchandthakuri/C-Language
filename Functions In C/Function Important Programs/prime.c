#include<stdio.h>
void prime(int x);
int main()
{
    int n;

    printf("Enter a number: ");
    scanf("%d",&n);

    prime(n);

    return 0;
}

void prime(int x)
{
    //x=n

    int factors=0;
    int i;

    for(i=1;i<=x;i++)
    {
        if(x%i==0)
        {
            factors++;
        }
        
    }

    if(factors==2)
    {
        printf("%d is a prime number.\n",x);
    }else
    {
        printf("%d is not a prime number.\n",x);
    }


}