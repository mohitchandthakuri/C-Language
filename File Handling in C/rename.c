#include<stdio.h>
int main()
{

    //rename("oldfilename","newfilename");

    int output= rename("temp.txt","temporary.txt");

    if(output==0)
    {
        printf("File renamed successfully.");
    }
    else
    {
        printf("Unable to rename file.");
    }


    return 0;
}