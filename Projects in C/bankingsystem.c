#include <stdio.h>
int createbank(void);
int depositemoney(void);

int main(void)
{
    int input = 0;

    printf("1) Create a bank account\n");
    printf("2) Deposit money\n");
    printf("3) Withdraw money\n");
    printf("4) Check account balance\n");
    printf("5) Transfer money between accounts\n");
    printf("6) Display transaction history\n");

    printf("Choose one(1/2/3/4/5/6): ");
    scanf("%d", &input);

    if (input == 1)
    {
    createbank();
    }else if (input == 2)
    {
    depositemoney();
    }
        

    return 0;
}



// function definition for creating bank account
int createbank(void)
{
    FILE *ptr = fopen("bank.txt", "w");

    int initial = 1000;
    int account_number;
    char name[20];
    long long phone_number;
    char email[50];
    float balance;

    if (ptr == NULL)
    {
        perror("Unable to open bank.txt");
        return 1;
    }

    printf("Enter your name: ");
    scanf("%19s", name);
    printf("Enter your phone number: ");
    scanf("%I64d", &phone_number);
    printf("Enter your email: ");
    scanf("%49s", email);
    printf("Enter the money you want to deposite in your account for the first time:");
    scanf("%f",&balance);

    account_number = initial;
    initial++;

    fprintf(ptr, "Name: %s\n Account Number: %d\n Phone Number: %I64d\n Email: %s\n Balance: %.2f\n",name,
         account_number, phone_number, email, balance);
    fclose(ptr);

    return 0;
}

//function definition for depositing money
int depositemoney(void)
{

    FILE*ptr;
    ptr=fopen("bank.txt","r");

    if (ptr == NULL)
    {
        perror("Unable to open bank.txt");
        return 1;
    }
    
    float depositingmoney;
    float newbalance;
    float balance;
    float previousbalance;
    fscanf(ptr, "previousbalance:%.2f",balance);
    

    printf("Enter the amount you want to deposite in your account:");
    scanf("%f",&depositingmoney);

    newbalance = previousbalance + depositingmoney;

    fprintf(ptr, "balance:%.2f",newbalance);
    printf("Money deposited successfully. New balance: %.2f\n", newbalance);
    fclose(ptr);

    return 0;
}