/*******************************************************
 Statement - Simpson's 1/3 rule for the integral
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
    printf("How many parts (an even number)? ");
    scanf("%d", &parts);
    if (parts < 2 || parts % 2 != 0)
    {
        printf("Simpson's rule needs 2, 4, 6 or more parts.\n");
        getch();
        return 0;
    }

    width = (to - from) / parts;
    if (parts <= 12)
        printf("\n     x      f(x)  counts\n");
    for (i = 0; i <= parts; i++)
    {
        x = from + i * width;
        if (i == 0 || i == parts)
            factor = 1;
        else
            factor = i % 2 == 1 ? 4 : 2;
        sum = sum + factor * f(x);
        if (parts <= 12)
            printf("%6.3f %9.6f  %d\n", x, f(x), factor);
    }
    printf("\nIntegral: %.6f\n", sum * width / 3);

    getch();
    return 0;
}

/*
Output

Integral from and to: 0 1
How many parts (an even number)? 6

     x      f(x)  counts
 0.000  1.000000  1
 0.167  0.972973  4
 0.333  0.900000  2
 0.500  0.800000  4
 0.667  0.692308  2
 0.833  0.590164  4
 1.000  0.500000  1

Integral: 0.785398
*/
