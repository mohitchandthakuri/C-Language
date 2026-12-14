//Inputing matrices, adding them, multiplying them, transposing them.
#include<stdio.h>
int main()
{
    int i,j,k;
    int row=3,column=3;
    int A[row][column],B[row][column],R[row][column];


    for(i=0;i<row;i++) //First Matrix
    {
        for(j=0;j<column;j++)
        {
            printf("Enter A[%d][%d]: ",i+1,j+1);
            scanf("%d",&A[i][j]);
        }
    }


    for(i=0;i<row;i++)  //Second Matrix
    {
        for(j=0;j<column;j++)
        {
            printf("Enter B[%d][%d]: ",i+1,j+1);
            scanf("%d",&B[i][j]);
        }
    }

    //Addition, Transpose of Addition, Multiplication 
    
    
    
    
    //Addition
    for(i=0;i<row;i++)
    {
        for(j=0;j<column;j++)
        {
            R[i][j]=A[i][j]+B[i][j];
        }
    }

    //Displaying resultant matrix
    printf("The matrix obtained after addition of A and B matrix is\n");
    for(i=0;i<row;i++)
    {
        for(j=0;j<column;j++)
        {
           printf("R[%d][%d]=%d\t",i+1,j+1,R[i][j]);
        }
        printf("\n");
    }

    printf("\n\n");


    //Transpose of R
    printf("The transpose of R matrix is\n");
    for(i=0;i<column;i++)
    {
        for(j=0;j<row;j++)
        {
            printf("R[%d][%d]=%d\t",j+1,i+1,R[j][i]);
        }
        printf("\n");
    }

    //Multiplication of A and B

    for(i=0;i<row;i++)
    {
        for(j=0;j<column;j++)
        {
            R[i][j]=0;

            for(k=0;k<row;k++)
            {
                R[i][j]=R[i][j]+A[i][k]*B[k][j];
            }
        }
    }

    printf("The matrix obtained by multiplying A and B is\n");

    for(i=0;i<row;i++)
    {
        for(j=0;j<column;j++)
        {
           printf("R[%d][%d]=%d\t",i+1,j+1,R[i][j]);
        }
        printf("\n");
        }
    


















    return 0;
}