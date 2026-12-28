/*******************************************************
 Statement - Print a pyramid of stars
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int rows, row, space, star;
    clrscr();

    printf("How many rows (1 to 20)? ");
    scanf("%d", &rows);
    if (rows < 1 || rows > 20)
    {
        printf("Please enter 1 to 20.\n");
        getch();
        return 0;
    }

    /* Every row: first the spaces, then the stars */
    for (row = 1; row <= rows; row++)
    {
        for (space = 1; space <= rows - row; space++)
        {
            printf(" ");
        }
        for (star = 1; star <= 2 * row - 1; star++)
        {
            printf("*");
        }
        printf("\n");
    }

    getch();
    return 0;
}

/*
Output

How many rows (1 to 20)? 5
    *
   ***
  *****
 *******
*********
*/
