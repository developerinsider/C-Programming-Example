/*******************************************************
 Statement - Check whether a number is positive,
             negative or zero
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    double number;
    clrscr();

    printf("Enter a number: ");
    scanf("%lf", &number);

    if (number > 0)
    {
        printf("The number is positive.\n");
    }
    else if (number < 0)
    {
        printf("The number is negative.\n");
    }
    else
    {
        printf("The number is zero.\n");
    }

    getch();
    return 0;
}

/*
Output

Run 1
Enter a number: -7.5
The number is negative.

Run 2
Enter a number: 0
The number is zero.
*/
