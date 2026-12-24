/*******************************************************
 Statement - Check whether a number is a perfect number
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int number, divisor;
    long sum = 0;
    clrscr();

    printf("Enter a number: ");
    scanf("%d", &number);

    /* No divisor is larger than half of the number */
    for (divisor = 1; divisor <= number / 2; divisor++)
    {
        if (number % divisor == 0)
        {
            sum = sum + divisor;
        }
    }

    if (number > 0 && sum == number)
    {
        printf("%d is a perfect number.\n", number);
    }
    else
    {
        printf("%d is not a perfect number.\n", number);
    }

    getch();
    return 0;
}

/*
Output

Run 1
Enter a number: 28
28 is a perfect number.

Run 2
Enter a number: 36
36 is not a perfect number.
*/
