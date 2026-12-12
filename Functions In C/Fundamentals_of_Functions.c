//function declaration, function call and function definition

#include<stdio.h> 
int mohit(); //Function Declaration
int main(){

    int m=1;

    while(m<=3){
       mohit();    //Function Call
        m++;
    }


return 0;
}
 

int mohit(){ 
    printf("Kailali Multiple Campus\n");
}
