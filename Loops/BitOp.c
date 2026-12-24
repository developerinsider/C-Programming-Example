/*******************************************************
 Statement - Convert a decimal number to binary
             with bitwise operators
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

void printBinary(int number);

int main(void)
{
    int number;
    clrscr();

    printf("Enter an integer: ");
    scanf("%d", &number);

    printf("In binary: ");
    printBinary(number);

    getch();
    return 0;
}

void printBinary(int number)
{
    /* An int has 16 bits in Turbo C++ and 32 bits in GCC.
       Start with a 1 at the first position from the left. */
    int bits = sizeof(int) * 8;
    unsigned mask = 1u << (bits - 1);

    while (mask != 0)
    {
        if ((number & mask) != 0)
            printf("1");
        else
            printf("0");

        /* Move the 1 one position to the right */
        mask = mask >> 1;
    }
}

/*
Output

Run 1
Enter an integer: 10
In binary: 0000000000001010

Run 2
Enter an integer: -1
In binary: 1111111111111111
*/
