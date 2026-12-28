/*******************************************************
 Statement - Calculate the power of a number
             with recursion
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define LIMIT 100

double power(double base, int exponent);

int main(void)
{
    double base;
    int exponent;
    clrscr();

    printf("Enter the base: ");
    scanf("%lf", &base);
    printf("Enter the exponent: ");
    scanf("%d", &exponent);

    if (exponent < -LIMIT || exponent > LIMIT)
    {
        printf("Please enter an exponent from %d to %d.\n",
               -LIMIT, LIMIT);
    }
    else if (base == 0 && exponent < 0)
    {
        printf("0 has no negative powers.\n");
    }
    else
    {
        printf("Result: %.10g\n", power(base, exponent));
    }

    getch();
    return 0;
}

double power(double base, int exponent)
{
    /* Here the calls end */
    if (exponent == 0)
    {
        return 1;
    }

    /* A negative exponent means 1 divided by the power */
    if (exponent < 0)
    {
        return 1 / power(base, -exponent);
    }

    return base * power(base, exponent - 1);
}

/*
Output

Run 1
Enter the base: 5
Enter the exponent: 3
Result: 125

Run 2
Enter the base: 2
Enter the exponent: -3
Result: 0.125
*/
