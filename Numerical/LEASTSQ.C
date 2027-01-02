/*******************************************************
 Statement - Least squares: the best straight line
             through some points
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 15

int main(void)
{
    double x[MAX], y[MAX], a, b, line, error = 0;
    double sumX = 0, sumY = 0, sumXY = 0, sumXX = 0, below;
    int n, i;
    clrscr();

    printf("How many points (2 to %d)? ", MAX);
    scanf("%d", &n);
    if (n < 2 || n > MAX)
    {
        printf("Please enter 2 to %d.\n", MAX);
        getch();
        return 0;
    }
    printf("x and y of each point:\n");
    for (i = 0; i < n; i++)
    {
        scanf("%lf %lf", &x[i], &y[i]);
        sumX = sumX + x[i];
        sumY = sumY + y[i];
        sumXY = sumXY + x[i] * y[i];
        sumXX = sumXX + x[i] * x[i];
    }

    below = n * sumXX - sumX * sumX;
    if (below == 0)
    {
        printf("All points have the same x.\n");
        getch();
        return 0;
    }
    b = (n * sumXY - sumX * sumY) / below;
    a = (sumY - b * sumX) / n;
    printf("\ny = %.3f + %.3f * x\n", a, b);

    printf("\n       x        y     line    error\n");
    for (i = 0; i < n; i++)
    {
        line = a + b * x[i];
        printf("%8.2f %8.2f %8.2f %8.2f\n", x[i], y[i], line,
               y[i] - line);
        error = error + (y[i] - line) * (y[i] - line);
    }
    printf("\nSum of the squares: %.3f\n", error);

    getch();
    return 0;
}

/*
Output

How many points (2 to 15)? 5
x and y of each point:
1 2
2 4.1
3 5.9
4 8.2
5 9.8

y = 0.090 + 1.970 * x

       x        y     line    error
    1.00     2.00     2.06    -0.06
    2.00     4.10     4.03     0.07
    3.00     5.90     6.00    -0.10
    4.00     8.20     7.97     0.23
    5.00     9.80     9.94    -0.14

Sum of the squares: 0.091
*/
