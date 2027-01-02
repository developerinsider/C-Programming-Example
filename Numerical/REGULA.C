/*******************************************************
 Statement - Regula falsi (false position) for x^3 - 4x - 9 = 0
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <math.h>
#include <conio.h>

#define MAX 20

double f(double x)
{
    return x * x * x - 4 * x - 9;
}

int main(void)
{
    double a, b, x = 0, old, change = 1;
    int step;
    clrscr();

    printf("Root between: ");
    scanf("%lf %lf", &a, &b);
    if (f(a) * f(b) > 0)
    {
        printf("f must have different signs at both ends.\n");
        getch();
        return 0;
    }

    printf("\nStep          a          b          x       f(x)\n");
    for (step = 1; step <= MAX && change > 0.000001; step++)
    {
        old = x;
        x = a - f(a) * (b - a) / (f(b) - f(a));
        printf("%4d %10.6f %10.6f %10.6f %10.6f\n", step, a, b,
               x, f(x));

        /* Keep the part in which the sign changes */
        if (f(a) * f(x) <= 0)
            b = x;
        else
            a = x;
        change = fabs(x - old);
    }
    printf("\nRoot: %.5f\n", x);

    getch();
    return 0;
}

/*
Output

Root between: 2 3

Step          a          b          x       f(x)
   1   2.000000   3.000000   2.600000  -1.824000
   2   2.600000   3.000000   2.693252  -0.237227
   3   2.693252   3.000000   2.704918  -0.028912
   4   2.704918   3.000000   2.706333  -0.003495
   5   2.706333   3.000000   2.706504  -0.000422
   6   2.706504   3.000000   2.706525  -0.000051
   7   2.706525   3.000000   2.706528  -0.000006
   8   2.706528   3.000000   2.706528  -0.000001

Root: 2.70653
*/
