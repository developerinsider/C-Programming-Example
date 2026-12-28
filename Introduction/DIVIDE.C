/*******************************************************
 Statement - Find the quotient and the remainder
             of a division
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int dividend, divisor;
    clrscr();

    printf("Enter the dividend and the divisor: ");
    scanf("%d %d", &dividend, &divisor);

    if (divisor == 0)
    {
        printf("You cannot divide by 0.\n");
        getch();
        return 0;
    }

    printf("Quotient : %d\n", dividend / divisor);
    printf("Remainder: %d\n", dividend % divisor);

    /* With the cast to double, C keeps the decimals */
    printf("Decimal  : %.2f\n", (double) dividend / divisor);

    getch();
    return 0;
}

/*
Output

Run 1
Enter the dividend and the divisor: 17 5
Quotient : 3
Remainder: 2
Decimal  : 3.40

Run 2
Enter the dividend and the divisor: -17 5
Quotient : -3
Remainder: -2
Decimal  : -3.40
*/
