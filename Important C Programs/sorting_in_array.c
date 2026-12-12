#include<stdio.h>
int search(int x);
int main()
{

    int input;

    printf("Enter the number to search: ");
    scanf("%d",&input);
    search(input);

    return 0;
}

//function definition for searching the number in the array
int search(int x){

    int numbers[10]={1,2,3,4,5,6,7,8,9,10};

    if(x==numbers[0])
    {
    printf("The number is located at numbers[%d]",0);
    }
    else if(x==numbers[1])
    {
    printf("Found it! The number is located at numbers[%d]",1); 
    }
    else if(x==numbers[2])
    {
    printf("Found it! The number is located at numbers[%d]",2); 
    }
    else
    {
    printf("Number not found!\n");
    }

    
}