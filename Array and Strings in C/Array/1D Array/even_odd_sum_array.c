#include<stdio.h>
int main()
{

    int i,n,evensum=0,oddsum=0;

    printf("Enter size of array: ");
    scanf("%d",&n);

    int arr[n];

    for(i=0;i<n;i++) //Input
    {
        printf("Enter element %d: ",i+1);
        scanf("%d",&arr[i]);
    }

    for(i=0;i<n;i++)
    {
        if(arr[i]%2==0)
        {
            evensum=evensum+arr[i];
        }else if(arr[i]%2!=0)
        {
            oddsum=oddsum+arr[i];
        }else
        {

        }
    }

    printf("The sum of even numbers of the array is %d and sum of odd number of the array is %d",evensum,oddsum);

    return 0;
}