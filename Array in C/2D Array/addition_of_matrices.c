#include<stdio.h>
int main()
{

    int matrix1[3][3];
    int matrix2[3][3];
    int result[3][3];
    int i,j;

    for(i=0;i<3;i++) //first matrix
    {
        for(j=0;j<3;j++)
        {
            printf("Enter element matrix1[%d][%d]: ",i,j);
            scanf("%d",&matrix1[i][j]);
        }
    }

    for(i=0;i<3;i++) //second matrix
    {
        for(j=0;j<3;j++)
        {
            printf("Enter element matrix2[%d][%d]: ",i,j);
            scanf("%d",&matrix2[i][j]);
        }
    }

    for(i=0;i<3;i++) //adding matrices
    {
        for(j=0;j<3;j++)
        {
           result[i][j]=matrix1[i][j]+matrix2[i][j];
        }
    }

    for(i=0;i<3;i++) //displaying resultant matrix
    {
        for(j=0;j<3;j++)
        {
            printf("a%d%d=%d\t",i+1,j+1,result[i][j]);
        }
        printf("\n");
    }

    return 0;
}