/*
Structure: Structure is a user defined data type that is used to group variables of any 
type

Syntax: struct structure_name //struct mohit
{

data_type variable1; //member1 //char name[20];
data_type varaibel1; //member1 //int age;

};

struct structure_name structure_variable // struct mohit m

*/

#include<stdio.h>
struct mohit
{
    char name[20];
    int age;
    long long int phone;

};
void main()
{

    struct mohit m;

    printf("Enter your name: ");
    scanf("%s",m.name);

    printf("Enter your age: ");
    scanf("%d",&m.age);

    printf("Enter your phone number: ");
    scanf("%lld",&m.phone);

    printf("Name: %s\n Age: %d\n Phone: %lld\n",m.name,m.age,m.phone);

    
}