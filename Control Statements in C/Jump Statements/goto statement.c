#include<stdio.h>
int main()
{

    

    int input;

    printf("1) 1\n");
    printf("2) 2\n");

    printf("Choose one(1/2): ");
    scanf("%d",&input);

    if(input==1)
    {
    goto mohit;
    }
    else
    {
    goto lok;
    }
    
    mohit:
    printf("Hello World\n");
    goto finish;

    lok:
    printf("K xa Kmcians\n");

    finish:

    return 0;
}