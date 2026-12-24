/*******************************************************
 Statement - Convert a binary number to a decimal number
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    long binary, rest;
    int digit, base = 1, decimal = 0, valid = 1;
    clrscr();

    printf("Enter a binary number (up to 10 digits): ");
    scanf("%ld", &binary);

    rest = binary;
    while (rest > 0)
    {
        digit = (int)(rest % 10);
        if (digit > 1)
        {
            valid = 0;
        }
        decimal = decimal + digit * base;
        base = base * 2;
        rest = rest / 10;
    }

    if (valid && binary >= 0)
    {
        printf("Binary %ld is decimal %d\n", binary, decimal);
    }
    else
    {
        printf("A binary number has only the digits 0 and 1.\n");
    }

    getch();
    return 0;
}

/*
Output

Run 1
Enter a binary number (up to 10 digits): 10101
Binary 10101 is decimal 21

Run 2
Enter a binary number (up to 10 digits): 10201
A binary number has only the digits 0 and 1.
*/
