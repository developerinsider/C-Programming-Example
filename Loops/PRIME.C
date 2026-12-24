/*******************************************************
 Statement - Check whether a number is a prime number
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    long number, divisor;
    int isPrime = 1;
    clrscr();

    printf("Enter a number: ");
    scanf("%ld", &number);

    if (number < 2)
    {
        isPrime = 0;
    }

    /* If the number has divisors, one of them is not larger
       than its square root. We can stop there. */
    for (divisor = 2; divisor <= number / divisor; divisor++)
    {
        if (number % divisor == 0)
        {
            isPrime = 0;
            break;
        }
    }

    if (isPrime)
    {
        printf("%ld is a prime number.\n", number);
    }
    else
    {
        printf("%ld is not a prime number.\n", number);
    }

    getch();
    return 0;
}

/*
Output

Run 1
Enter a number: 97
97 is a prime number.

Run 2
Enter a number: 91
91 is not a prime number.
*/
