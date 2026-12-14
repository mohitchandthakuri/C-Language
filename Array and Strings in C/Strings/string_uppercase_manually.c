/*
formula:- lowercase-uppercase=32
*/


#include<stdio.h>
int main()
{

    char string[10]; //apple
    char new_string[10];
    int i=0;

    printf("Enter any lowercase string: ");
    scanf("%s",string);

    for(i=0;string[i]!='\0';i++)
    {
        new_string[i]=string[i]-32;
        i++;
    }
    new_string[i]='\0';

    printf("%s",new_string);

    return 0;
}