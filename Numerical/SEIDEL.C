/*******************************************************
 Statement - Gauss-Seidel method for linear equations
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <math.h>
#include <conio.h>

#define MAX 5
#define STEPS 15

int main(void)
{
    double a[MAX][MAX + 1], x[MAX], sum, change, largest;
    int n, i, j, step;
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
        for (j = 0; j <= n; j++)
            scanf("%lf", &a[i][j]);
        x[i] = 0;    /* the first guess */
    }
    for (i = 0; i < n; i++)
    {
        if (a[i][i] == 0)
        {
            printf("No 0 is allowed on the diagonal.\n");
            getch();
            return 0;
        }
    }

    printf("\nStep");
    for (i = 0; i < n; i++)
        printf("        x%d", i + 1);
    printf("\n");

    step = 0;
    do
    {
        step++;
        largest = 0;
        for (i = 0; i < n; i++)
        {
            /* Solve equation i for x[i] with the newest values */
            sum = a[i][n];
            for (j = 0; j < n; j++)
                if (j != i)
                    sum = sum - a[i][j] * x[j];
            sum = sum / a[i][i];
            change = fabs(sum - x[i]);
            if (change > largest)
                largest = change;
            x[i] = sum;
        }
        printf("%4d", step);
        for (i = 0; i < n; i++)
            printf("%10.4f", x[i]);
        printf("\n");
    } while (largest > 0.0001 && step < STEPS && largest < 10000);

    if (largest > 0.0001)
        printf("\nThe values do not settle. Try another order.\n");
    else
        printf("\nDone after %d steps.\n", step);

    getch();
    return 0;
}

/*
Output

How many equations (1 to 5)? 3
Each row: the numbers of x1 to x3, then the result
10 2 1 9
1 10 -1 -22
-2 3 10 22

Step        x1        x2        x3
   1    0.9000   -2.2900    3.0670
   2    1.0513   -1.9984    3.0098
   3    0.9987   -1.9989    2.9994
   4    0.9998   -2.0000    3.0000
   5    1.0000   -2.0000    3.0000
   6    1.0000   -2.0000    3.0000

Done after 6 steps.
*/
