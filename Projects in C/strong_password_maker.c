/*
=====Requirements for a strong password======

-->Length: 8 characters(Compulsory)
-->Uppercase letters: At least one(A–Z)
-->Lowercase letters: At least one(a–z)
-->Numbers: At least one(0–9)
-->Special characters: At least one(@, #, !, $...)

NOTE:Avoid names, birthdays, phone numbers
*/

#include<stdio.h>
#include<string.h>
void password_strength_checker(char passkey[8]);
void error();
int main()
{

	char passkey[8];
	printf("Create password: ");
	scanf("%s",passkey);

	if(strlen(passkey)==8)
	{
		password_strength_checker(passkey);	
		return 1;

	}else{
		error();
	}

	return 0;
}



void password_strength_checker(char passkey[8])
{

	int i=0,capital=0,small=0,number=0,special=0;

	for(i=0;i<8;i++)
	{
		if(passkey[i]>=65 && passkey[i]<=90)
		{
		capital++;
	    }else if(passkey[i]>=97 && passkey[i]<=122)
	    {
		small++;
	    }else if(passkey[i]>=48 && passkey[i]<=57)
		{
		number++;
		}
		else if( (passkey[i]>=33 && passkey[i]<=47)   ||  (passkey[i]>=58 && passkey[i]<=64) )
		{
		special++;
		}
		else
		{

		}
}

if(capital>=1 && small>=1 && number>=1 && special>=1)
{
    int input=0;
	printf("You have successfully created your password. It is %s",passkey);
    printf("\n");
    printf("Press 1 to create again: ");
	scanf("%d",&input);

	if(input==1)
	{
	main();
    }

}else
{
	error();
}
	
}


void error()
{
	int input;

    printf("\n");
	printf("Unable to create your password. Please follow all the instructions given below and try again.\n");
	printf("1)Length: 8 characters(Compulsory)\n");
	printf("2)Uppercase letters: At least one(A-Z)\n");
	printf("3)Lowercase letters: At least one(a-z)\n");
	printf("4)Numbers: At least one(0-9)\n");
	printf("5)Special Characters: At least one\n");
	printf("\n");

	printf("Press 1 to create again: ");
	scanf("%d",&input);

	if(input==1)
	{
	main();
    }

}