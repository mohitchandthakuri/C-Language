#include<stdio.h>
struct students{
    char name[10];
    int age;
    int class;
    long long int phone;
};
int main()
{
    
    int i,n;

    printf("Enter no of students: ");
    scanf("%d",&n);

    struct students p[n];

    for(i=1;i<=n;i++)
    {
        printf("Enter name of student %d: ",i);
        scanf("%s",p[i].name);
        printf("Enter age of that student: ");
        scanf("%d",p[i].age);
        printf("Enter class of that student: ");
        scanf("%d",p[i].class);
        printf("Enter phone of that student: ");
        scanf("%d",p[i].phone);
        
    }

    for(i=1;i<=n;i++)
    {
        printf("%d) NAME: %s\t AGE: %d\t CLASS: %d\t PHONE: %d\n",i,p[i].name, p[i].age, p[i].class, p[i].phone);
    }
    
    return 0;


}