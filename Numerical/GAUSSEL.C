/*******************************************************
 Statement - Gauss elimination for linear equations
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <math.h>
#include <conio.h>

#define MAX 5

int main(void)
{
    double a[MAX][MAX + 1], x[MAX], factor, swap;
    int n, i, j, k, best;
    clrscr();

    printf("How many equations (1 to %d)? ", MAX);
    scanf("%d", &n);
    if (n < 1 || n > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }
    printf("Each row: the numbers of x1 to x%d, then the result\n",
           n);
    for (i = 0; i < n; i++)
        for (j = 0; j <= n; j++)
            scanf("%lf", &a[i][j]);

    for (k = 0; k < n; k++)
    {
        /* The largest number of the column moves up */
        best = k;
        for (i = k + 1; i < n; i++)
            if (fabs(a[i][k]) > fabs(a[best][k]))
                best = i;
        if (fabs(a[best][k]) < 0.000001)
        {
            printf("There is not exactly one solution.\n");
            getch();
            return 0;
        }
        for (j = 0; j <= n; j++)
        {
            swap = a[k][j];
            a[k][j] = a[best][j];
            a[best][j] = swap;
        }

        /* Make zeros below it */
        for (i = k + 1; i < n; i++)
        {
            factor = a[i][k] / a[k][k];
            a[i][k] = 0;
            for (j = k + 1; j <= n; j++)
                a[i][j] = a[i][j] - factor * a[k][j];
        }
    }

    printf("\nAfter the elimination:\n");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j <= n; j++)
            printf("%9.3f", a[i][j]);
        printf("\n");
    }

    /* The last row has one unknown, the one above it two */
    for (i = n - 1; i >= 0; i--)
    {
        x[i] = a[i][n];
        for (j = i + 1; j < n; j++)
            x[i] = x[i] - a[i][j] * x[j];
        x[i] = x[i] / a[i][i];
    }
    printf("\n");
    for (i = 0; i < n; i++)
        printf("x%d = %.3f\n", i + 1, x[i]);

    getch();
    return 0;
}

/*
Output

How many equations (1 to 5)? 3
Each row: the numbers of x1 to x3, then the result
2 1 -1 8
-3 -1 2 -11
-2 1 2 -3

After the elimination:
   -3.000   -1.000    2.000  -11.000
    0.000    1.667    0.667    4.333
    0.000    0.000    0.200   -0.200

x1 = 2.000
x2 = 3.000
x3 = -1.000
*/
