/*******************************************************
 Statement - Runge-Kutta method of fourth order
             for dy/dx = x + y
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

/* The slope of the curve at the point x, y */
double f(double x, double y)
{
    return x + y;
}

int main(void)
{
    double x, y, end, h, k1, k2, k3, k4;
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

    steps = (int)((end - x) / h + 0.5);
    printf("\n     x       k1       k2       k3       k4"
           "         y\n");
    printf("%6.3f %45.5f\n", x, y);
    for (i = 1; i <= steps; i++)
    {
        /* Four slopes: at the start, twice in the middle
           and at the end of the step */
        k1 = f(x, y);
        k2 = f(x + h / 2, y + h * k1 / 2);
        k3 = f(x + h / 2, y + h * k2 / 2);
        k4 = f(x + h, y + h * k3);
        y = y + h * (k1 + 2 * k2 + 2 * k3 + k4) / 6;
        x = x + h;
        if (i <= 15 || i == steps)
            printf("%6.3f %8.5f %8.5f %8.5f %8.5f %9.5f\n",
                   x, k1, k2, k3, k4, y);
    }

    getch();
    return 0;
}

/*
Output

Start x and y: 0 1
End x and step: 0.5 0.1

     x       k1       k2       k3       k4         y
 0.000                                       1.00000
 0.100  1.00000  1.10000  1.10500  1.21050   1.11034
 0.200  1.21034  1.32086  1.32638  1.44298   1.24281
 0.300  1.44281  1.56495  1.57105  1.69991   1.39972
 0.400  1.69972  1.83470  1.84145  1.98386   1.58365
 0.500  1.98365  2.13283  2.14029  2.29768   1.79744
*/
