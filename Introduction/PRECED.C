/*******************************************************
 Statement - Show which operator C calculates first
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int a = 2, b = 3, c = 4;
    clrscr();

    printf("a = %d, b = %d, c = %d\n\n", a, b, c);

    /* Times and divided by come before plus and minus */
    printf("a + b * c      = %d\n", a + b * c);
    printf("(a + b) * c    = %d\n\n", (a + b) * c);

    /* On the same level, C goes from left to right */
    printf("c / a * b      = %d\n", c / a * b);
    printf("c / (a * b)    = %d\n\n", c / (a * b));

    /* Plus comes before a comparison. True is 1, false is 0. */
    printf("a + b > c      = %d\n", a + b > c);
    printf("a + (b > c)    = %d\n\n", a + (b > c));

    /* AND comes before OR */
    printf("a || b && 0    = %d\n", a || b && 0);
    printf("(a || b) && 0  = %d\n", (a || b) && 0);

    getch();
    return 0;
}

/*
Output

a = 2, b = 3, c = 4

a + b * c      = 14
(a + b) * c    = 20

c / a * b      = 6
c / (a * b)    = 0

a + b > c      = 1
a + (b > c)    = 2

a || b && 0    = 1
(a || b) && 0  = 0
*/
