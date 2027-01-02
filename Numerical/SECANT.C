/*******************************************************
 Statement - Secant method for x^3 - 4x - 9 = 0
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <math.h>
#include <conio.h>

#define MAX 15

double f(double x)
{
    return x * x * x - 4 * x - 9;
}

int main(void)
{
    double a, b, next, change = 1;
    int step;
    clrscr();

    printf("Two start values: ");
    scanf("%lf %lf", &a, &b);

    printf("\nStep          a          b     next x\n");
    for (step = 1; step <= MAX && change > 0.000001; step++)
    {
        if (fabs(f(b) - f(a)) < 0.000000001)
        {
            printf("The line is flat here. Start again.\n");
            getch();
            return 0;
        }
        /* Where does the line through both points hit zero? */
        next = b - f(b) * (b - a) / (f(b) - f(a));
        printf("%4d %10.6f %10.6f %10.6f\n", step, a, b, next);
        change = fabs(next - b);
        a = b;
        b = next;
    }

    if (change > 0.000001)
        printf("\nNo root after %d steps.\n", MAX);
    else
        printf("\nRoot: %.6f\n", b);

    getch();
    return 0;
}

/*
Output

Two start values: 2 3

Step          a          b     next x
   1   2.000000   3.000000   2.600000
   2   3.000000   2.600000   2.693252
   3   2.600000   2.693252   2.707193
   4   2.693252   2.707193   2.706524
   5   2.707193   2.706524   2.706528
   6   2.706524   2.706528   2.706528

Root: 2.706528
*/
