#include<stdio.h>
int main()
{

    FILE*ptr;
    ptr=fopen("mohit.txt","r");

    if(ptr==NULL)
    {
        printf("File couldn,t be opened!");
    }else
    {



    printf("File opened successfully\n");

    
    

    fclose(ptr);



    return 0;
}
}