/*******************************************************
 Statement - Swap two numbers with XOR,
             without a third variable
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int a, b;
    clrscr();

    printf("Enter two integers: ");
    scanf("%d %d", &a, &b);

    a = a ^ b;    /* a now holds the difference of both */
    b = a ^ b;    /* the difference and b give the old a */
    a = a ^ b;    /* the difference and old a give the old b */

    printf("After the swap: a = %d, b = %d\n", a, b);

    getch();
    return 0;
}

/*
Output

Enter two integers: 23 34
After the swap: a = 34, b = 23
*/
