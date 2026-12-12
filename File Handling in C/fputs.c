#include<stdio.h>
int main()
{

    FILE*ptr;
    ptr=fopen("mohit.txt","w");

    if(ptr==NULL)
    {
        return 1;
    }

    fputs("Student Records\n",ptr);

    fclose(ptr);

    return 0;
}