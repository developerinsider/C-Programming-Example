/*******************************************************
 Statement - Check whether a number
             is an Armstrong number
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    long number, rest, power, sum = 0;
    int digits = 0, digit, i;
    clrscr();

    printf("Enter a number with up to 8 digits: ");
    scanf("%ld", &number);

    if (number < 0 || number > 99999999L)
    {
        printf("Please enter 0 to 99999999.\n");
        getch();
        return 0;
    }

    /* Count the digits */
    rest = number;
    while (rest > 0)
    {
        digits++;
        rest = rest / 10;
    }

    /* Raise each digit to this power and add the results */
    rest = number;
    while (rest > 0)
    {
        digit = rest % 10;
        power = 1;
        for (i = 1; i <= digits; i++)
        {
            power = power * digit;
        }
        sum = sum + power;
        rest = rest / 10;
    }

    printf("Sum of the powers: %ld\n", sum);

    if (sum == number)
    {
        printf("%ld is an Armstrong number.\n", number);
    }
    else
    {
        printf("%ld is not an Armstrong number.\n", number);
    }

    getch();
    return 0;
}

/*
Output

Run 1
Enter a number with up to 8 digits: 153
Sum of the powers: 153
153 is an Armstrong number.

Run 2
Enter a number with up to 8 digits: 123
Sum of the powers: 36
123 is not an Armstrong number.
*/
