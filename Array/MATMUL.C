/*******************************************************
 Statement - Multiply two matrices
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 5

void readMatrix(int matrix[MAX][MAX], int rows, int columns);
void printMatrix(int matrix[MAX][MAX], int rows, int columns);

int main(void)
{
    int a[MAX][MAX], b[MAX][MAX], product[MAX][MAX];
    int rowsA, columnsA, rowsB, columnsB;
    int i, j, k;
    clrscr();

    printf("Rows and columns of the first matrix: ");
    scanf("%d %d", &rowsA, &columnsA);
    printf("Rows and columns of the second matrix: ");
    scanf("%d %d", &rowsB, &columnsB);

    if (rowsA < 1 || rowsA > MAX || columnsA < 1 || columnsA > MAX
        || rowsB < 1 || rowsB > MAX || columnsB < 1
        || columnsB > MAX || columnsA != rowsB)
    {
        printf("These matrices cannot be multiplied.\n");
        getch();
        return 0;
    }

    printf("Enter the first matrix:\n");
    readMatrix(a, rowsA, columnsA);
    printf("Enter the second matrix:\n");
    readMatrix(b, rowsB, columnsB);

    for (i = 0; i < rowsA; i++)
    {
        for (j = 0; j < columnsB; j++)
        {
            /* Row i of a times column j of b */
            product[i][j] = 0;
            for (k = 0; k < columnsA; k++)
                product[i][j] += a[i][k] * b[k][j];
        }
    }

    printf("Product:\n");
    printMatrix(product, rowsA, columnsB);

    getch();
    return 0;
}

void readMatrix(int matrix[MAX][MAX], int rows, int columns)
{
    int i, j;

    for (i = 0; i < rows; i++)
        for (j = 0; j < columns; j++)
            scanf("%d", &matrix[i][j]);
}

void printMatrix(int matrix[MAX][MAX], int rows, int columns)
{
    int i, j;

    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < columns; j++)
            printf("%6d", matrix[i][j]);
        printf("\n");
    }
}

/*
Output

Rows and columns of the first matrix: 2 3
Rows and columns of the second matrix: 3 2
Enter the first matrix:
1 2 3
4 5 6
Enter the second matrix:
7 8
9 10
11 12
Product:
    58    64
   139   154
*/
