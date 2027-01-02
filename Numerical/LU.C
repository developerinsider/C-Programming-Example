/*******************************************************
 Statement - LU decomposition for linear equations
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <math.h>
#include <conio.h>

#define MAX 4

void show(const char *name, double m[MAX][MAX], int n)
{
    int i, j;

    printf("\n%s\n", name);
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
            printf("%9.3f", m[i][j]);
        printf("\n");
    }
}

int main(void)
{
    double a[MAX][MAX], lower[MAX][MAX], upper[MAX][MAX];
    double b[MAX], y[MAX], x[MAX], sum;
    int n, i, j, k;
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
    {
        for (j = 0; j < n; j++)
        {
            scanf("%lf", &a[i][j]);
            lower[i][j] = i == j;
            upper[i][j] = 0;
        }
        scanf("%lf", &b[i]);
    }

    for (k = 0; k < n; k++)
    {
        for (j = k; j < n; j++)          /* a row of U */
        {
            sum = 0;
            for (i = 0; i < k; i++)
                sum = sum + lower[k][i] * upper[i][j];
            upper[k][j] = a[k][j] - sum;
        }
        if (fabs(upper[k][k]) < 0.000001)
        {
            printf("A 0 on the diagonal. Swap two rows.\n");
            getch();
            return 0;
        }
        for (i = k + 1; i < n; i++)      /* a column of L */
        {
            sum = 0;
            for (j = 0; j < k; j++)
                sum = sum + lower[i][j] * upper[j][k];
            lower[i][k] = (a[i][k] - sum) / upper[k][k];
        }
    }
    show("L:", lower, n);
    show("U:", upper, n);

    /* First L * y = b from the top, then U * x = y from below */
    for (i = 0; i < n; i++)
    {
        y[i] = b[i];
        for (j = 0; j < i; j++)
            y[i] = y[i] - lower[i][j] * y[j];
    }
    for (i = n - 1; i >= 0; i--)
    {
        x[i] = y[i];
        for (j = i + 1; j < n; j++)
            x[i] = x[i] - upper[i][j] * x[j];
        x[i] = x[i] / upper[i][i];
    }
    printf("\n");
    for (i = 0; i < n; i++)
        printf("x%d = %.3f\n", i + 1, x[i]);

    getch();
    return 0;
}

/*
Output

How many equations (1 to 4)? 3
Each row: the numbers of x1 to x3, then the result
2 1 1 7
4 3 3 19
8 7 9 49

L:
    1.000    0.000    0.000
    2.000    1.000    0.000
    4.000    3.000    1.000

U:
    2.000    1.000    1.000
    0.000    1.000    1.000
    0.000    0.000    2.000

x1 = 1.000
x2 = 2.000
x3 = 3.000
*/
