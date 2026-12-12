/* WAP in c to enter 10 integers into an array and do the following questions.
1) Display prime numbers
2) Find sum of prime numbers and display sum.
3) Find the factorial of sum.
4) Check whether the sum is palindrome or not.
5) Check whether the sum is armstrong or not.
*/

#include <stdio.h>
void main()
{
    // variables
    int i, j, factor,sum=0,wow;
    int numbers[10];

    // Input
    for (i = 0; i < 10; i++)
    {
        printf("Enter %d element of the array: ",i);
        scanf("%d", &numbers[i]);
    }

    // Processing
    for (i = 0; i < 10; i++)
    {
        factor = 0;

        for (j = 1; j <= numbers[i]; j++)
        {
            if (numbers[i] % j == 0)
            {
                factor++;
            }
        }

        if (factor == 2) //prime number checking condition
        {
            printf("%d\t", numbers[i]); //Output
            sum+=numbers[i];
            wow=sum;
        }
    }

    printf("\n\n");

    printf("The sum of prime numbers of the array is %d\n",sum);

    //Question 3: Factorial of Sum
    int fact=1;
    for(i=1;i<=sum;i++)
    {
    fact=fact*i;
    }
    printf("The factorial of sum is %d\n",fact);

    //Question 4: Palindrome or not
    int reverse=0;
    int remainder;

    while(sum!=0)
    {
        remainder=sum%10;
        reverse=reverse*10+remainder;
        sum=sum/10;
    }

    if(sum==reverse)
    {
        printf("The sum is a palindrome number\n");
    }else
    {
         printf("The sum is not a palindrome number\n");  
    }


    //Question 5: Armstrong or not
    sum=0;
    while(wow!=0)
    {
    remainder=wow%10;
    sum=sum+remainder*remainder*remainder;
    wow=wow/10;
    }

    if(wow==sum)
    {
        printf("The sum is a armstrong number\n");
    }else
    {
        printf("The sum is not a armstrong number\n");
    }






















}
