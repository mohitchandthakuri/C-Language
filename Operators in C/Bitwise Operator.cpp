//Bitwise Operator
#include<stdio.h>
int main(){
	
	// 1) Bitwise AND Operator (&)
	
	int a=10; // a=10 in decimal; a=1010 in binary 
	int b=12; // b in decimal; b=1100 in binary
	int c=a&b; // (1010)&(1100)->>>>> 1000(Obtained by AND Operation)
	printf("%d\n\n\n\n",c);  // c=1000 in binary c=8 in decimal;
	
	// 2) Bitwise OR Operator  (|)
	
	 a=10; // a=10 in decimal; a=1010 in binary 
	 b=12; // b in decimal; b=1100 in binary
	 c=a|b; // (1010)|(1100)->1110 (:-Obtained by OR Operation)
	printf("%d\n\n\n",c);  // c=1110 in binary; c=14 in decimal;
	
	// 2) Bitwise Complement Operator  (~)
	//~a=-(a+1)
	
	a=14;
	b=~a; //b=-(14+1)=-15
	printf("%d\n\n\n",b);
	
	
	// 4) left shift operator
	
	a=10; //a=10 in decimal; a=1010 in binary
	b=a<<1; //b=(1010+0)=10100 in binary; b=20 in decimal
	printf("%d\n\n\n",b);
	
	// 4) Right shift operator
	
	a=10; //a=10 in decimal; a=1010 in binary
	b=a>>1; //b=(1010-0)=101 in binary; b=5 in decimal
	printf("%d\n\n\n",b);
	
	
	
	
	
	
	
	
	
	
	return 0;
}
