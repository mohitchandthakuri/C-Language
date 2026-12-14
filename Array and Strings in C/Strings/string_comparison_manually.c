#include<stdio.h>
#include<string.h>
int main()
{

    char s1[10];
    char s2[10];
    int i;


    printf("Enter first strings: ");
    scanf("%s",s1);

    printf("Enter second strings: ");
    scanf("%s",s2);

    i=0;
    while(s1[i]==s2[i] && s1[i]!='\0')
    {
        i++;
    }

    if(s1[i]>s2[i])
    {
        printf("s1>s2");
    }
    else if(s1[i]<s2[i])
    {
        printf("s1<s2");
    } else
    {
        printf("s1=s2");
    }

    return 0;
}

/*NOTE:- The program should compare the unequal character. To compare unequal character, we should know 
the position of unequal characters in both string. The unequal character comes after same characters. so 
firstly we have to find no of same characters. no of same characters is the position of unequal character.
*/