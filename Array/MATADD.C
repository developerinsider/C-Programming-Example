/*******************************************************
 Statement - Add and subtract two matrices
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 5

void readMatrix(int matrix[MAX][MAX], int rows, int columns);

int main(void)
{
    int a[MAX][MAX], b[MAX][MAX];
    int rows, columns, i, j;
    clrscr();

    printf("Rows and columns (1 to %d): ", MAX);
    scanf("%d %d", &rows, &columns);
    if (rows < 1 || rows > MAX || columns < 1 || columns > MAX)
    {
        printf("Please enter two numbers from 1 to %d.\n", MAX);
        getch();
        return 0;
    }

    printf("First matrix, row by row:\n");
    readMatrix(a, rows, columns);
    printf("Second matrix:\n");
    readMatrix(b, rows, columns);

    printf("Sum:\n");
    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < columns; j++)
        {
            printf("%7d", a[i][j] + b[i][j]);
        }
        printf("\n");
    }

    printf("Difference:\n");
    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < columns; j++)
        {
            printf("%7d", a[i][j] - b[i][j]);
        }
        printf("\n");
    }

    getch();
    return 0;
}

void readMatrix(int matrix[MAX][MAX], int rows, int columns)
{
    int i, j;

    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < columns; j++)
        {
            scanf("%d", &matrix[i][j]);
        }
    }
}

/*
Output

Rows and columns (1 to 5): 3 3
First matrix, row by row:
1 2 3
4 5 6
7 8 9
Second matrix:
9 8 7
6 5 4
3 2 1
Sum:
     10     10     10
     10     10     10
     10     10     10
Difference:
     -8     -6     -4
     -2      0      2
      4      6      8
*/
