//nested is loop inside loop.
#include<stdio.h>
int main()
{

    /*For printing this type of patterns, we generally use nested loop

    *****
    *****
    *****
    *****
    *****
    
    */

    int i,j;

    for(i=1;i<=5;i++)
    {
    for(j=1;j<=5;j++)
    {
    printf("*\t");
    }
    printf("\n");
    }

    
return 0;
}