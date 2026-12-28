/*******************************************************
 Statement - Print Floyd's triangle
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int rows, row, place, number = 1;
    clrscr();

    printf("How many rows (1 to 15)? ");
    scanf("%d", &rows);
    if (rows < 1 || rows > 15)
    {
        printf("Please enter 1 to 15.\n");
        getch();
        return 0;
    }

    for (row = 1; row <= rows; row++)
    {
        /* Row 1 has one number, row 2 has two numbers */
        for (place = 1; place <= row; place++)
        {
            printf("%4d", number);
            number++;
        }
        printf("\n");
    }

    getch();
    return 0;
}

/*
Output

How many rows (1 to 15)? 5
   1
   2   3
   4   5   6
   7   8   9  10
  11  12  13  14  15
*/
