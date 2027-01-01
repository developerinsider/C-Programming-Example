/*******************************************************
 Statement - Newton-Raphson method for x^3 - 4x - 9 = 0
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

/* The derivative: how steep is f at this place? */
double slope(double x)
{
    return 3 * x * x - 4;
}

int main(void)
{
    double x, next, change = 1;
    int step;
    clrscr();

    printf("Start value: ");
    scanf("%lf", &x);

    printf("\nStep          x         f(x)       next x\n");
    for (step = 1; step <= MAX && change > 0.000001; step++)
    {
        if (fabs(slope(x)) < 0.000001)
        {
            printf("The curve is flat here. Start again.\n");
            getch();
            return 0;
        }
        next = x - f(x) / slope(x);
        printf("%4d %10.6f %12.6f %12.6f\n", step, x, f(x), next);
        change = fabs(next - x);
        x = next;
    }

    if (change > 0.000001)
        printf("\nNo root after %d steps.\n", MAX);
    else
        printf("\nRoot: %.6f\n", x);

    getch();
    return 0;
}

/*
Output

Start value: 3

Step          x         f(x)       next x
   1   3.000000     6.000000     2.739130
   2   2.739130     0.594723     2.706998
   3   2.706998     0.008451     2.706528
   4   2.706528     0.000002     2.706528

Root: 2.706528
*/
