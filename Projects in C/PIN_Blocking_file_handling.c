// Developed by Mohit Chand Thakuri
#include<stdio.h>
int passkey(int retrived_password);
int main()
{
    FILE *ptr;
    ptr=fopen("data.txt","w");
    if(ptr == NULL)
    {
        printf("Error: could not open data.txt for writing.\n");
        return 1;
    }

    int password;
    int temp;

    printf("Set new password: ");
    scanf("%d",&password);
    
    fprintf(ptr,"PASSWORD: %d",password);
    
    if(fclose(ptr) != 0)
    {
        printf("Error: could not close data.txt after writing.\n");
        return 1;
    }

    printf("\n");

    printf("Lets check how this system works");
    printf("\n");

    ptr=fopen("data.txt","r");
    if(ptr == NULL)
    {
        printf("Error: could not open data.txt for reading.\n");
        return 1;
    }

    printf("Enter the password that you set: ");
    scanf("%d",&temp);

    int retrived_password;
    if(fscanf(ptr,"PASSWORD: %d",&retrived_password) != 1)
    {
        printf("Error: invalid password data in data.txt.\n");
        fclose(ptr);
        return 1;
    }
    if(fclose(ptr) != 0)
    {
        printf("Error: could not close data.txt after reading.\n");
        return 1;
    }

    if(temp==retrived_password)
    {
        printf("Correct Password");
        return 1;
    }else
    {
        passkey(retrived_password);
    }

    return 0;
}


int passkey(int retrived_password)
{
    int temp;
    int i;
    
    for(i=4;i>0;i--)
    {
    printf("Wrong Password! %d attempts left.\n",i-1);
    printf("Try again: ");
    scanf("%d",&temp);
    
    if(temp==retrived_password)
    {
        printf("Correct Password.");
        return 1;
    }
    else
    {

    }

    }

    printf("PIN Blocked! Try again after 24 hours.");
    return 0;
}