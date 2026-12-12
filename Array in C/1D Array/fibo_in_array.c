#include<stdio.h>
int main()
{
    int i,n;

    printf("Enter no of terms of the fibonacci series: ");
    scanf("%d",&n);

    int arr[n];

    arr[0]=0; //first element of series
    arr[1]=1; //second element of series

    for(i=2;i<n-2;i++)
    {
        arr[i]=arr[i-1]+arr[i-2];
    }

    for(i=0;i<n;i++)
    {
        printf("%d\t",arr[i]);
    }



    return 0;
}