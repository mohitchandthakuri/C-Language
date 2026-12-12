#include<stdio.h>
int main()
{

    FILE*ptr;
    ptr=fopen("mohit.txt","a");

    char name[20]="Elon_Musk";
    int age=45;
    long long int phone=9876524364;

    //Adding data into an existing file without erasing previous data
    fprintf(ptr,"NAME:%s\t AGE:%d\t PHONE:%lld\n",name,age,phone);

    printf("Records added successfully.");

    fclose(ptr);


    return 0;
}