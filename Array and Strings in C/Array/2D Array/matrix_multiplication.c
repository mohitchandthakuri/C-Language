#include<stdio.h>
void main(void)
{

    int i,j,k;
    int A[3][3];
    int B[3][3];
    int R[3][3];

    //Entering first Matrix
    for(i=0;i<3;i++)
    {
        for(j=0;j<3;j++)
        {
            printf("Enter A[%d][%d]: ",i+1,j+1);
            scanf("%d",&A[i][j]);
        }
    }

    //Entering second Matrix
    for(i=0;i<3;i++)
    {
        for(j=0;j<3;j++)
        {
            printf("Enter B[%d][%d]: ",i+1,j+1);
            scanf("%d",&B[i][j]);
        }
    }

    //Multiplying matrices
    for(i=0;i<3;i++)
    {
        for(j=0;j<3;j++)
        {
            R[i][j]=0;
            for(k=0;k<3;k++)
            {
                R[i][j]=R[i][j]+A[i][k]*B[k][j];
            }
        }
    }

    //Output

    //Matrix1
    printf("Matrix 1\n");
    for(i=0;i<3;i++)
    {
        for(j=0;j<3;j++)
        {
            printf("A[%d][%d]=%d\t",i+1,j+1,A[i][j]);
        }
        printf("\n");
    }
    printf("\n");

    //Matrix2
    printf("Matrix 2\n");
    for(i=0;i<3;i++)
    {
        for(j=0;j<3;j++)
        {
            printf("B[%d][%d]=%d\t",i+1,j+1,B[i][j]);
        }
        printf("\n");
    }
    printf("\n");

    //Resultant Matrix
    printf("Matrix obtained after multiplying Matrix1 and Matrix 2\n");
    for(i=0;i<3;i++)
    {
        for(j=0;j<3;j++)
        {
            printf("R[%d][%d]=%d\t",i+1,j+1,R[i][j]);
        }
        printf("\n");
    }

}