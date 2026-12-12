#include<stdio.h>
#define pass 1234
int userdetail();
float moneyadd(int x);
float moneywithdraw(int x);
float sendmoneytobanks(int x);



int main(){
	
	int i, pin;
	
	//Checking PIN Initially
	for(i=1;i<=3;i++)
	{
	printf("Enter your pin:");
	scanf("%d",&pin);
	if(pin==pass){
	userdetail();
	break;
	}else{
	int n=3;
	printf("Wrong PIN. %d attempts left\n",3-i);
}
	
}//end of for loop
	
return 0;
}


int userdetail(){ //function definition
	
	int input;
	float balance=5000;
	
	printf("\n");
	printf("Features\n\n");
	printf("1) Check Balance\n");
	printf("2) Deposite Money\n");
	printf("3) Withdraw Money\n");
	printf("4) Change PIN\n");
	printf("5) Send Money\n");
	printf("6) Exit\n\n");
	printf("Choose one(1/2/3/4/5/6):");
	scanf("%d",&input);
	
	switch(input){
		int pin;
		int i;
		int casee3input;
		
		case 1: //Check Balance
		printf("\n");
		printf("Your balance is %.2f",balance);
		break;
		
		case 2: //Deposit Money
		for(i=1;i<=3;i++)
     	{
	    printf("Enter your pin:");
     	scanf("%d",&pin);
	
    	if(pin==pass){
    		
    	float result=moneyadd(balance);
    	printf("\n");
    	printf("The total money in your wallet is %.2f\n",result);
	    
		}else{
	    int n=3;
	    printf("Wrong PIN. %d attempts left\n",3-i);
	    }
     	}
	    break;
		
		case 3: //Withdraw Money
		
		for(i=1;i<=3;i++)
     	{
	    printf("Enter your pin:");
     	scanf("%d",&pin);
	
    	if(pin==pass){
    		
    	float result=moneywithdraw(balance);
    	printf("\n");
    	printf("The total money in your wallet is %.2f\n",result);
	    
		}else{
	    int n=3;
	    printf("Wrong PIN. %d attempts left\n",3-i);
	    }
     	}
		
		
		
		break;
		case 4: //Change PIN
		break;
		
		
		
		case 5: //Send Money
		printf("1) Send money to bank accounts\n");
		printf("2) Send money to wallets\n");
		printf("Choose one(1/2):");
		scanf("%d",&casee3input);

		if(casee3input==1){
			float result=sendmoneytobanks(balance);
		}else if(casee3input==2)
		{
			
		}else{
			printf("404 Not Found!\n");
		}
		break;
		
		
		default:
	    printf("This feature is coming soon!");
		break;
		
		}//end of switch
	

	
}//end of main function
	
	
//function definition for money adding
float moneyadd(int x){
	float newbalance;
	printf("Enter the money that you want to add:");
	scanf("%f",&newbalance);
	return x+newbalance;
	
}


//function definition for money withdrawing
float moneywithdraw(int x){
	float newbalance;
	printf("Enter the money that you want to withdraw:");
	scanf("%f",&newbalance);
	
	if(newbalance<=x){
		printf("%.2f is successfully withdrawn\n",newbalance);
	return x-newbalance;
}else{
	printf("Insufficient money!\n");
}
	
}



//functon definition for sending money to banks
float sendmoneytobanks(int x){
int moneytransfer;
int receiverbankaccount=192019500017;

	printf("Enter the money you want to send:");
	scanf("%d",&moneytransfer);
	printf("Enter receiver's account number:");
	scanf("%d",&receiverbankaccount);
    if(moneytransfer<=x){

		int i,pin;
		for(i=1;i<=3;i++)
     	{
	    printf("Enter your pin:");
     	scanf("%d",&pin);
	
    	if(pin==pass){
    		
    	printf("%d is successfully sent.\n",moneytransfer);
		printf("Your new balance is %d",x-moneytransfer);
    	printf("\n");
	    
		}else{
	    int n=3;
	    printf("Wrong PIN. %d attempts left\n",3-i);
	    }
     	}

    }else{
	printf("Insufficient money!");
	}



}
