#include<stdio.h>
int main()
{

    int output=remove("temp.txt");

    if(output==0)
    {
        printf("File deleted successfully.");
    }
    else
    {
        printf("Unable to delete file.");
    }


    return 0;
}