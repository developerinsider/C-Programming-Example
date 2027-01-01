/*******************************************************
 Statement - Trapezoidal rule for the integral
             of 1 / (1 + x^2)
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

double f(double x)
{
    return 1 / (1 + x * x);
}

int main(void)
{
    double from, to, width, x, sum = 0;
    int parts, i, factor;
    clrscr();

    printf("Integral from and to: ");
    scanf("%lf %lf", &from, &to);
    printf("How many parts? ");
    scanf("%d", &parts);
    if (parts < 1)
    {
        printf("Please enter 1 or more.\n");
        getch();
        return 0;
    }

    width = (to - from) / parts;
    if (parts <= 12)
        printf("\n     x      f(x)  counts\n");
    for (i = 0; i <= parts; i++)
    {
        x = from + i * width;
        factor = (i == 0 || i == parts) ? 1 : 2;
        sum = sum + factor * f(x);
        if (parts <= 12)
            printf("%6.3f %9.6f  %d\n", x, f(x), factor);
    }
    printf("\nIntegral: %.6f\n", sum * width / 2);

    getch();
    return 0;
}

/*
Output

Integral from and to: 0 1
How many parts? 6

     x      f(x)  counts
 0.000  1.000000  1
 0.167  0.972973  2
 0.333  0.900000  2
 0.500  0.800000  2
 0.667  0.692308  2
 0.833  0.590164  2
 1.000  0.500000  1

Integral: 0.784241
*/
