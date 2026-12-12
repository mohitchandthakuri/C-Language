/*
--> Function is a collection/block of code that is used to perform any specific task.
Function has mainly three parts: Function declaration, funcion call and function definition



(i) Function declaration
-> Function declaration is the the process of telling the compiler about the function name, 
its parameters and the return type.

Syntax: return_type function name (parameters);

Example: int add (int a, int b);
--> This means we are declaring a function named "add" that uses two values and will return
 any integer value to the caller.





 (ii) Function Call
 --> Function call is the process of transfering the control of program execution to the 
 function definition.

 Syntax: function_name(arguments/values);

 Example: add(2,3);
 --> This means are calling "add" function and sending the values 2 and 3 to the function 
 definiton.





 (iii) Function definition
 --> Function definition is the main part of function where main codes are written that have 
 to be executed.

 Syntax: return_type function_name (parameters)
 {
 code to execute
 }

 Example: int add(int a, int b) // here a=2, b=3 
 {

 return a+b; //a+b will be returned to the caller
 
 }

*/

#include<stdio.h>
void printer(); //function declaration
int main()
{

    printer(); //function call

    return 0;
}

void printer() //function definition
{
    printf("Hello World!\n");
}