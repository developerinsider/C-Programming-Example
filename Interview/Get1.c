/*******************************************************
 Statement - Get to 1 with the squares of the digits
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

/* Replace a number by the sum of the squares of its digits.
   Repeat this until only one digit is left.
   Print YES if this digit is 1, otherwise print NO.

   82 -> 64 + 4 = 68 -> 36 + 64 = 100 -> 1 + 0 + 0 = 1 -> YES
   67 -> 85 -> 89 -> 145 -> 42 -> 20 -> 4 -> NO */

#include <stdio.h>
#include <conio.h>

long squareSum(long number);

int main(void)
{
    int cases, i;
    long number;
    clrscr();

    printf("How many numbers? ");
    scanf("%d", &cases);

    for (i = 1; i <= cases; i++)
    {
        printf("Number %d: ", i);
        scanf("%ld", &number);

        while (number > 9)
        {
            number = squareSum(number);
        }

        printf("%s\n", number == 1 ? "YES" : "NO");
    }

    getch();
    return 0;
}

long squareSum(long number)
{
    long sum = 0;
    int digit;

    while (number > 0)
    {
        digit = (int)(number % 10);
        sum = sum + digit * digit;
        number = number / 10;
    }

    return sum;
}

/*
Output

How many numbers? 3
Number 1: 82
YES
Number 2: 1
YES
Number 3: 67
NO
*/
