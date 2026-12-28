/*******************************************************
 Statement - Add all numbers from 1 to n
             with a loop and with a formula
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    long last, i, sum = 0;
    clrscr();

    printf("Add all numbers from 1 to: ");
    scanf("%ld", &last);

    /* From 46341 on, the formula below is too large for a long */
    if (last < 1 || last > 46340L)
    {
        printf("Please enter 1 to 46340.\n");
        getch();
        return 0;
    }

    for (i = 1; i <= last; i++)
    {
        sum = sum + i;
    }

    printf("Loop   : %ld\n", sum);
    printf("Formula: %ld\n", last * (last + 1) / 2);

    getch();
    return 0;
}

/*
Output

Add all numbers from 1 to: 100
Loop   : 5050
Formula: 5050
*/
