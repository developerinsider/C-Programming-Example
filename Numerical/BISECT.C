/*******************************************************
 Statement - Bisection method for x^3 - 4x - 9 = 0
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <math.h>
#include <conio.h>

double f(double x)
{
    return x * x * x - 4 * x - 9;
}

int main(void)
{
    double a, b, middle, tolerance;
    int step = 0;
    clrscr();

    printf("Root between: ");
    scanf("%lf %lf", &a, &b);
    printf("Tolerance: ");
    scanf("%lf", &tolerance);
    if (f(a) * f(b) > 0 || tolerance < 0.000001)
    {
        printf("f must have different signs at both ends,\n");
        printf("and the tolerance must be at least 0.000001.\n");
        getch();
        return 0;
    }

    printf("\nStep       a        b   middle  f(middle)\n");
    do
    {
        middle = (a + b) / 2;
        step++;
        printf("%4d %8.5f %8.5f %8.5f %10.5f\n", step, a, b,
               middle, f(middle));

        /* Keep the half in which the sign changes */
        if (f(a) * f(middle) <= 0)
            b = middle;
        else
            a = middle;
    } while (fabs(b - a) > tolerance);

    printf("\nRoot: %.4f\n", (a + b) / 2);

    getch();
    return 0;
}

/*
Output

Root between: 2 3
Tolerance: 0.0001

Step       a        b   middle  f(middle)
   1  2.00000  3.00000  2.50000   -3.37500
   2  2.50000  3.00000  2.75000    0.79688
   3  2.50000  2.75000  2.62500   -1.41211
   4  2.62500  2.75000  2.68750   -0.33911
   5  2.68750  2.75000  2.71875    0.22092
   6  2.68750  2.71875  2.70312   -0.06108
   7  2.70312  2.71875  2.71094    0.07942
   8  2.70312  2.71094  2.70703    0.00905
   9  2.70312  2.70703  2.70508   -0.02604
  10  2.70508  2.70703  2.70605   -0.00851
  11  2.70605  2.70703  2.70654    0.00027
  12  2.70605  2.70654  2.70630   -0.00412
  13  2.70630  2.70654  2.70642   -0.00192
  14  2.70642  2.70654  2.70648   -0.00083

Root: 2.7065
*/
