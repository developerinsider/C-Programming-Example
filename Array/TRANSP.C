/*******************************************************
 Statement - Find the transpose of a matrix
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 8

int main(void)
{
    int matrix[MAX][MAX], transpose[MAX][MAX];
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

    printf("Enter the matrix, row by row:\n");
    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < columns; j++)
        {
            scanf("%d", &matrix[i][j]);
        }
    }

    /* Row i becomes column i */
    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < columns; j++)
        {
            transpose[j][i] = matrix[i][j];
        }
    }

    /* Rows and columns have changed their places */
    printf("Transpose:\n");
    for (i = 0; i < columns; i++)
    {
        for (j = 0; j < rows; j++)
        {
            printf("%7d", transpose[i][j]);
        }
        printf("\n");
    }

    getch();
    return 0;
}

/*
Output

Rows and columns (1 to 8): 2 3
Enter the matrix, row by row:
1 2 3
4 5 6
Transpose:
      1      4
      2      5
      3      6
*/
