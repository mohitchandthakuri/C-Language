#include<stdio.h>
int main(){
	
	char input;
	
	printf("Enter a character:");
	scanf("%c",input);
	
	switch(input){
		
		case 'a':
		case 'A':
			printf("appleAPPLE\n");
		
		case 'b':
		case 'B':
			printf("ballBALL\n");
			
		case 'c':
		case 'C':
			printf("catCAT\n");
			
		default:
			
		printf("Uppercase alphabets except first three alphabets are\n\n");
			
		for(int i=68;i<=90;i++){
			printf("%c\n",i);
		}
		
		printf("Lowercase alphabets except first three alphabets are\n\n");
		
		for(int i=100;i<=122;i++){
			printf("%c\n",i);
		}
		
	}
		
		
	return 0;
}
