#include<stdio.h>
int main()
{

    int i=0;
    int count=0;
    char name[20];

    printf("Enter a string: ");
    scanf("%s",name);

    while(name[i]!= '\0') ///A-Z, a-z, 1-1, 2.4
    {
        count++;
        i++;
    }

    printf("%d\n",count);
 
    return 0;
}