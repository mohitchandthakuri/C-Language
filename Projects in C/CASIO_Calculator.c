#include<stdio.h>
#include<math.h>
int add(int a, int b);
int sub(int a, int b);
int mul(int a, int b);
float div(int a, int b);
int fact(int n);
float permutation(int n, int r);
float combination(int n, int r);
float unitconversion();
void currency_converter();
int main(){
	
	//Variable
	int input;
	
	printf("Welcome to CASIO Fx-991ES PLUS (Developed By Mohit Chand)\n\n");
	
	printf("1) Addition\n");
	printf("2) Substraction\n");
	printf("3) Multiplication\n");
	printf("4) Division\n");
	printf("5) Factorial\n");
	printf("6) Permutation\n");
	printf("7) Combination\n");
	printf("8) Sqaure root\n");
	printf("9) Unit Conversion\n");
	printf("10) Currency Conversion\n\n");
	printf("Select one(1/2/3/4/5/6/7/8/9):-");

	scanf("%d",&input);
	
	switch(input)
	{
		int a,b,n,r,result; //Variables used for different calculations int this calculator
		float Result;
		
		case 1:
			//Addition
			printf("Enter two numbers:-");
			scanf("%d%d",&a,&b);
			result=add(a,b);
			printf("%d+%d=%d",a,b,result);
		break;
		
		
		case 2:
			//Substraction
			printf("Enter two numbers:-");
			scanf("%d%d",&a,&b);
			result=sub(a,b);
			printf("%d-%d=%d",a,b,result);
		break;
		
		case 3:
			//Multiplication
			printf("Enter two numbers:-");
			scanf("%d%d",&a,&b);
			result=mul(a,b);
			printf("%d*%d=%d",a,b,result);
		break;
		
		case 4:
			//Division
			printf("Enter two numbers:-");
			scanf("%d%d",&a,&b);
			result=div(a,b);
			printf("%d/%d=%d",a,b,result);
		break;
		
		case 5:
			//Factorial
			printf("Enter a number:-");
			scanf("%d",&n);
			result=fact(n);
			printf("Factorial of %d is %d",n,result);
		break;
		
		case 6:
			//Permutation
			// p(n,r)=n!/(n-r)!
			printf("Make sure that r<=n!!!\nm");
			printf("Enter n:-");
			scanf("%d",&n);
			printf("Enter r:-");
			scanf("%d",&r);
			Result=permutation(n,r);
			printf("The permutation of %d objects taken %d at a time, p(n,r)=%.2f",n,r,Result);
			break;
		
		case 7:
			//Combination
			// c(n,r)=n!/(n-r)!.r!
			printf("Make sure that r<=n!!!");
			printf("Enter n:-");
			scanf("%d",&n);
			printf("Enter r:-");
			scanf("%d",&r);
			Result=combination(n,r);
			printf("The combination of %d objects taken %d at a time, C(n,r)=%.2f",n,r,Result);
		break;
		
		case 8:
			//Square root
		printf("Enter a square numeber:-");
		scanf("%d",&n);
		result=sqrt(n);
		printf("The square root of %d is %d",n,result);
		break;
		
		case 9:
			//Unit conversion
			printf("Select one(1/2):-\n\n");
			printf("1) Kilogram to Gram\n");
			printf("2) Kilometer to meter\n");
			printf("3) Kilogram to Quintal\n");

			
			scanf("%d",&n);
			if(n==1){
				//Kilogram to gram
				printf("Enter value in Kilogram:-");
				scanf("%d",&a);
				
				Result=a*1000;
				printf("%d KG= %.2f G",a,Result);
				
			}else if(n==2){
				//kilometer to meter
				printf("Enter value in Kilometer:-");
				scanf("%d",&a);
				
				Result=a*1000;
				printf("%d KM= %.2f M",a,Result);
			}

			else if(n==3)
			{
				//Kilogram to Quintal
				float kg,quintal;

				printf("Enter value in KG: ");
				scanf("%f",&kg);

				quintal=kg/100;
				printf("%.2f KG = %.2f Quintal",kg,quintal);

			}
		    
			break;

			case 10:
			//Currency Converter
			currency_converter();
			break;


		default:
			printf("This feature is coming soon!");
		break;
		}
	
	
return 0;
}


 //function definition for Addition
 int add(int a, int b){
 	return a+b;
 }

 //function definition for Substraction
 int sub(int a, int b){
 	return a-b;
 }
 
 //function definition for Multiplication
 int mul(int a, int b){
 	return a*b;
 }
 
 //function definition for Division
 float div(int a, int b){
 	return a/b;
 }
 
 //function definition for Factorial 
 int fact(int n){
 	int fact=1;
	int i;
	int one=1;
 	
 	if(n<0){
	printf("Factorial of negative numeber is not defined!");
	}else if(n==0 || n==1){
	printf("Factorial of %d is %d",n,one);	
	}else{
	for(i=1;i<=n;i++){
    fact=fact*i;
	}
	return fact;
			}
}
  
  //function definition for Permutation
  float permutation(int n, int r){
  	// p(n,r)=n!/(n-r)!
  	int numerator=fact(n);
  	int denomenator=fact(n-r);
  	return numerator/denomenator;
  }
  
  
  //function definition for Combination
  float combination(int n, int r){
  	// c(n,r)=n!/(n-r)!.r!
  	int numerator=fact(n);
  	int d1=fact(n-r);
  	int d2=fact(r);
  	int denomenator=d1*d2;
  	return numerator/denomenator;
  	
  }


  //function definition for currency converter
  void currency_converter()
  {

	int input;

	printf("1) NPR to INR\n");
	printf("2) INR to NPR\n");

	printf("Choose one(1/2): ");
	scanf("%d",&input);

	if(input==1) //NPR to INR
	{
		float inr,npr;

		printf("Enter value in NPR: ");
		scanf("%f",&npr);

		inr=npr/1.6;
		printf("%.2f NPR = %.2f INR",npr,inr);
	}
	else if(input==2) //INR to NPR
	{
		float inr,npr;

		printf("Enter value in INR: ");
		scanf("%f",&inr);

		npr=inr*1.6;
		printf("%.2f INR = %.2f NPR",inr,npr);
	}


  }