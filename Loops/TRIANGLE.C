/*******************************************************
 Statement - Print a triangle of stars
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int rows, row, star;
    clrscr();

    printf("How many rows (1 to 20)? ");
    scanf("%d", &rows);
    if (rows < 1 || rows > 20)
    {
        printf("Please enter 1 to 20.\n");
        getch();
        return 0;
    }

    for (row = 1; row <= rows; row++)
    {
        /* Row 1 gets one star, row 2 gets two stars */
        for (star = 1; star <= row; star++)
        {
            printf("* ");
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
* *
* * *
* * * *
* * * * *
*/
