/*******************************************************
 Statement - Euler's method for dy/dx = x + y
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <math.h>
#include <conio.h>

/* The slope of the curve at the point x, y */
double f(double x, double y)
{
    return x + y;
}

int main(void)
{
    double x, y, end, h, slope, c;
    int steps, i;
    clrscr();

    printf("Start x and y: ");
    scanf("%lf %lf", &x, &y);
    printf("End x and step: ");
    scanf("%lf %lf", &end, &h);
    if (h <= 0 || end <= x || (end - x) / h > 1000)
    {
        printf("This does not work.\n");
        getch();
        return 0;
    }

    /* The exact curve is y = c * e^x - x - 1 */
    c = (y + x + 1) / exp(x);
    steps = (int)((end - x) / h + 0.5);
    printf("\n     x         y     slope     exact\n");
    for (i = 0; i <= steps; i++)
    {
        slope = f(x, y);
        if (i <= 15 || i == steps)
            printf("%6.3f %9.5f %9.5f %9.5f\n", x, y, slope,
                   c * exp(x) - x - 1);
        y = y + h * slope;    /* one step along the slope */
        x = x + h;
    }

    getch();
    return 0;
}

/*
Output

Start x and y: 0 1
End x and step: 0.5 0.1

     x         y     slope     exact
 0.000   1.00000   1.00000   1.00000
 0.100   1.10000   1.20000   1.11034
 0.200   1.22000   1.42000   1.24281
 0.300   1.36200   1.66200   1.39972
 0.400   1.52820   1.92820   1.58365
 0.500   1.72102   2.22102   1.79744
*/
