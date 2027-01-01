/*******************************************************
 Statement - Show what the bitwise operators do
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

void show(const char *text, int number);

int main(void)
{
    int a, b;
    clrscr();

    printf("Enter two numbers from 0 to 255: ");
    scanf("%d %d", &a, &b);
    if (a < 0 || a > 255 || b < 0 || b > 255)
    {
        printf("Please enter 0 to 255.\n");
        getch();
        return 0;
    }

    show("a", a);
    show("b", b);
    printf("\n");
    show("a & b", a & b);
    show("a | b", a | b);
    show("a ^ b", a ^ b);
    show("~a", ~a & 255);           /* only the last 8 bits */
    show("a << 1", a << 1);
    show("a >> 1", a >> 1);

    getch();
    return 0;
}

/* Prints a number and its bits, from left to right */
void show(const char *text, int number)
{
    int bit;

    printf("%-7s = %3d   ", text, number);
    for (bit = 8; bit >= 0; bit--)
    {
        printf("%d", (number >> bit) & 1);
    }
    printf("\n");
}

/*
Output

Enter two numbers from 0 to 255: 12 10
a       =  12   000001100
b       =  10   000001010

a & b   =   8   000001000
a | b   =  14   000001110
a ^ b   =   6   000000110
~a      = 243   011110011
a << 1  =  24   000011000
a >> 1  =   6   000000110
*/
