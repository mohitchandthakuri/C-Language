/*
A do-while loop is a loop control structure that executes a block of code at least once, and 
then repeatedly executes it as long as a specified condition is true. Unlike a while loop, the 
condition is checked after the loop body executes

Syntax:

do 
{

code to be executed
increment/decrement;

} while (condition);


Example 1: Print Numbers 1 to 5
#include <stdio.h>

int main() 
{
    int i = 1;
    do 
    {
        printf("%d\n ", i);
        i++;

    } while (i <= 5);
    
    return 0;
}


Example 2: Condition False Initially
#include <stdio.h>

int main() 
{
    int i = 10;

    do 
    {
        printf("Hello\n");

    } while (i < 5);

    return 0;
}


*/

#include <stdio.h>

int main() 
{
    int i = 1;
    do 
    {
        printf("%d\n ", i);
        i++;

    } while (i <= 5);
    
    return 0;
}