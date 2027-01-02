/*******************************************************
 Statement - Print a matrix in a spiral
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 10

int main(void)
{
    int a[MAX][MAX], rows, columns, i, j;
    int top = 0, bottom, left = 0, right;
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
        for (j = 0; j < columns; j++)
            scanf("%d", &a[i][j]);

    bottom = rows - 1;
    right = columns - 1;
    printf("\nSpiral:");
    while (top <= bottom && left <= right)
    {
        for (j = left; j <= right; j++)         /* to the right */
            printf(" %d", a[top][j]);
        top++;
        for (i = top; i <= bottom; i++)         /* down */
            printf(" %d", a[i][right]);
        right--;
        if (top <= bottom)                      /* to the left */
            for (j = right; j >= left; j--)
                printf(" %d", a[bottom][j]);
        bottom--;
        if (left <= right)                      /* up */
            for (i = bottom; i >= top; i--)
                printf(" %d", a[i][left]);
        left++;
    }
    printf("\n");

    getch();
    return 0;
}

/*
Output

Rows and columns (1 to 10): 3 4
Matrix:
1 2 3 4
5 6 7 8
9 10 11 12

Spiral: 1 2 3 4 8 12 11 10 9 5 6 7
*/
