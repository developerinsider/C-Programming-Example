/*******************************************************
 Statement - Print a diamond of stars
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int rows, row, i;
    clrscr();

    printf("Enter the number of rows for the upper half: ");
    scanf("%d", &rows);

    /* The upper half: fewer spaces and more stars in every row */
    for (row = 1; row <= rows; row++)
    {
        for (i = 1; i <= rows - row; i++)
            printf(" ");
        for (i = 1; i <= 2 * row - 1; i++)
            printf("*");
        printf("\n");
    }

    /* The lower half: the same rows again, from large to small */
    for (row = rows - 1; row >= 1; row--)
    {
        for (i = 1; i <= rows - row; i++)
            printf(" ");
        for (i = 1; i <= 2 * row - 1; i++)
            printf("*");
        printf("\n");
    }

    getch();
    return 0;
}

/*
Output

Enter the number of rows for the upper half: 4
   *
  ***
 *****
*******
 *****
  ***
   *
*/
