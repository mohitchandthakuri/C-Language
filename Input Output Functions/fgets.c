#include<stdio.h>
int main()
{
    char input[6];

    printf("Enter any string: ");
    fgets(input,sizeof(input),stdin); //It safely reads characters, spaces, ..

    printf("%s",input);
    
    
    return 0;
}