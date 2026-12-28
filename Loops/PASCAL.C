/*******************************************************
 Statement - Print Pascal's triangle
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int rows, row, space, place, value;
    clrscr();

    printf("How many rows (1 to 13)? ");
    scanf("%d", &rows);
    if (rows < 1 || rows > 13)
    {
        printf("Please enter 1 to 13.\n");
        getch();
        return 0;
    }

    for (row = 1; row <= rows; row++)
    {
        /* The spaces put the row in the middle */
        for (space = 1; space <= rows - row; space++)
        {
            printf("  ");
        }

        /* Every row starts with 1. Each number gives the next. */
        value = 1;
        for (place = 1; place <= row; place++)
        {
            printf("%4d", value);
            value = value * (row - place) / place;
        }
        printf("\n");
    }

    getch();
    return 0;
}

/*
Output

How many rows (1 to 13)? 6
             1
           1   1
         1   2   1
       1   3   3   1
     1   4   6   4   1
   1   5  10  10   5   1
*/
