/*******************************************************
 Statement - Magic square: all rows, columns and diagonals
             have the same sum
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 13

int main(void)
{
    int square[MAX][MAX], n, i, j, number, row, column;
    clrscr();

    printf("Size (3, 5, 7, 9, 11 or 13): ");
    scanf("%d", &n);
    if (n < 3 || n > MAX || n % 2 == 0)
    {
        printf("An odd number from 3 to %d, please.\n", MAX);
        getch();
        return 0;
    }
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            square[i][j] = 0;

    row = 0;
    column = n / 2;    /* 1 is in the middle of the first row */
    for (number = 1; number <= n * n; number++)
    {
        square[row][column] = number;

        /* Go up and to the right, around the edges if needed */
        i = (row + n - 1) % n;
        j = (column + 1) % n;
        if (square[i][j] != 0)
            row = (row + 1) % n;    /* taken: one down */
        else
        {
            row = i;
            column = j;
        }
    }

    printf("\n");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
            printf("%4d", square[i][j]);
        printf("\n");
    }
    printf("\nEach row, column and diagonal: %d\n",
           n * (n * n + 1) / 2);

    getch();
    return 0;
}

/*
Output

Size (3, 5, 7, 9, 11 or 13): 5

  17  24   1   8  15
  23   5   7  14  16
   4   6  13  20  22
  10  12  19  21   3
  11  18  25   2   9

Each row, column and diagonal: 65
*/
