#include<stdio.h>
int main()
{

    FILE*ptr;
    ptr=fopen("mohit.txt","a");

    if(ptr==NULL)
    {
        return 1;
    }

    char name[20]="Mohit";
    int age=20;
    long long int phone=9742421534; 

    fprintf(ptr,"NAME:%s\t AGE:%d\t PHONE:%lld\n",name,age,phone);

    printf("Records written successfully.");

    fclose(ptr);


    return 0;
}