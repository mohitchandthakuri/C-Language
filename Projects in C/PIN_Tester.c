#include<stdio.h>
int password(int passkey) //function to check password
{
    for(int i=4;i>1;i--)
    {
        int temp;
        printf("%d attempts left. Try again: ",i-1);
        scanf("%d",&temp);
        if(temp==passkey)
        {
            printf("Correct Password");
            return 1;
        }
    }
    printf("PIN blocked. Try again after 24 hours");
    return 0;
}


int main()
{
    int temp,passkey;

        printf("Set new password: ");
        scanf("%d",&passkey);
        printf("\n");
        
        printf("Lets start checking how this system works\n");
        printf("Enter your password: ");
        scanf("%d",&temp);
        
        if(temp==passkey)
        {
            printf("Correct Password");
            return 1;

        }else{
        password(passkey);
        }
        
   return 0; 
}