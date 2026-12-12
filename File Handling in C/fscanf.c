#include<stdio.h>
int main()
{

    FILE*ptr;
    ptr=fopen("mohit.txt","r");

    char naam[20];
    int umer;
    long long int phone_number;

    //Retriving data from the file
    
    fscanf(ptr,"NAME:%s   AGE:%d  PHONE:%lld",naam,&umer,&phone_number);

    printf("Name: %s\t Age: %d\t Phone: %lld\n",naam, umer, phone_number);

    fclose(ptr);

    return 0;
}