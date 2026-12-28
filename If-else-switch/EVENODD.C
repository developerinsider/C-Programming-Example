/*******************************************************
 Statement - Check whether a number is even or odd
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int number;
    clrscr();

    printf("Enter a whole number: ");
    scanf("%d", &number);

    /* number % 2 is what is left after dividing by 2 */
    if (number % 2 == 0)
    {
        printf("%d is even.\n", number);
    }
    else
    {
        printf("%d is odd.\n", number);
    }

    getch();
    return 0;
}

/*
Output

Run 1
Enter a whole number: 24
24 is even.

Run 2
Enter a whole number: 7
7 is odd.
*/
