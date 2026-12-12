#include<stdio.h>
int main()
{

    int n,i;

    printf("Enter size of array: "); //Size of array
    scanf("%d",&n);

    int arr1[n];
    int arr2[n];

    for(i=0;i<n;i++) //Entering elements in array
    {
        printf("Enter element %d: ",i+1);
        scanf("%d",&arr1[i]);
    }

    //Reversing Array
    for(i=1;i<=n;i++)
    {
        arr2[n-i]=arr1[i-1];
    }

    //Displaying Reversed Array
    printf("The array after reversing is\n");
    for(i=0;i<n;i++)
    {
        printf("arr[%d]=%d\t",i,arr2[i]);
    }

    return 0;
}