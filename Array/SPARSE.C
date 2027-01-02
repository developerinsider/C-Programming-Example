/*******************************************************
 Statement - Sparse matrix: store only what is not 0
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 10

int main(void)
{
    int row[MAX * MAX], column[MAX * MAX], value[MAX * MAX];
    int rows, columns, i, j, x, count = 0;
    clrscr();

    printf("Rows and columns (1 to %d): ", MAX);
    scanf("%d %d", &rows, &columns);
    if (rows < 1 || rows > MAX || columns < 1 || columns > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }
    printf("Matrix:\n");
    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < columns; j++)
        {
            scanf("%d", &x);
            if (x != 0)
            {
                row[count] = i;
                column[count] = j;
                value[count] = x;
                count++;
            }
        }
    }

    printf("\nRow  Column  Value\n");
    for (i = 0; i < count; i++)
        printf("%3d %7d %6d\n", row[i], column[i], value[i]);
    printf("\n%d numbers, and %d in the matrix\n", 3 * count,
           rows * columns);

    /* To transpose it, go through it column by column */
    printf("\nTransposed:\nRow  Column  Value\n");
    for (j = 0; j < columns; j++)
        for (i = 0; i < count; i++)
            if (column[i] == j)
                printf("%3d %7d %6d\n", column[i], row[i],
                       value[i]);

    getch();
    return 0;
}

/*
Output

Rows and columns (1 to 10): 3 4
Matrix:
0 0 7 0
5 0 0 0
0 0 0 8

Row  Column  Value
  0       2      7
  1       0      5
  2       3      8

9 numbers, and 12 in the matrix

Transposed:
Row  Column  Value
  0       1      5
  2       0      7
  3       2      8
*/
