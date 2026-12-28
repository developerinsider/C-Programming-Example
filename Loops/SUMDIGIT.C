/*******************************************************
 Statement - Add the digits of a number
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    long number;
    int digit, sum = 0;
    clrscr();

    printf("Enter a number with up to 9 digits: ");
    scanf("%ld", &number);

    if (number < -999999999L || number > 999999999L)
    {
        printf("Please enter up to 9 digits.\n");
        getch();
        return 0;
    }

    /* A minus sign is not a digit */
    if (number < 0)
    {
        number = -number;
    }

    while (number > 0)
    {
        digit = number % 10;
        sum = sum + digit;
        number = number / 10;
    }

    printf("Sum of the digits: %d\n", sum);

    getch();
    return 0;
}

/*
Output

Run 1
Enter a number with up to 9 digits: 1729
Sum of the digits: 19

Run 2
Enter a number with up to 9 digits: -45
Sum of the digits: 9
*/
