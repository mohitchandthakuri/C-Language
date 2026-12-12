#include<stdio.h>
int main()
{

    int arr1[5]={1,1,1,1,1};
    int arr2[5];
    int i,matching_elements=0;

    for(i=1;i<=5;i++)
    {
       
    arr2[5-i]=arr1[i-1]; //arr2[4]=arr1[0]; arr2[3]=arr1[1];

    }

    for(i=0;i<5;i++)
    {
    if(arr1[i]==arr2[i])
    {
        matching_elements++;
    }
    }

    if(matching_elements==5)
    {
        printf("The array is palindrome.");
    }else
    {
        printf("The array is not palindrome.");
    }

    return 0;
}