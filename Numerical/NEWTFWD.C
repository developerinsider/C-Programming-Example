/*******************************************************
 Statement - Newton's forward interpolation
             with a difference table
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 8

int main(void)
{
    double d[MAX][MAX], first, step, wanted, u, factor, sum;
    int count, i, j;
    clrscr();

    printf("How many values (2 to %d)? ", MAX);
    scanf("%d", &count);
    printf("First x and the distance to the next: ");
    scanf("%lf %lf", &first, &step);
    if (count < 2 || count > MAX || step == 0)
    {
        printf("This does not work.\n");
        getch();
        return 0;
    }
    printf("All y values: ");
    for (i = 0; i < count; i++)
        scanf("%lf", &d[i][0]);
    printf("Find y for x = ");
    scanf("%lf", &wanted);

    /* Each column has the differences of the one before */
    for (j = 1; j < count; j++)
        for (i = 0; i < count - j; i++)
            d[i][j] = d[i + 1][j - 1] - d[i][j - 1];

    printf("\n       x        y   differences\n");
    for (i = 0; i < count; i++)
    {
        printf("%8g", first + i * step);
        for (j = 0; j < count - i; j++)
            printf("%9.3f", d[i][j]);
        printf("\n");
    }

    u = (wanted - first) / step;
    sum = d[0][0];
    factor = 1;
    for (j = 1; j < count; j++)
    {
        factor = factor * (u - j + 1) / j;
        sum = sum + factor * d[0][j];
    }
    printf("\nu = %.3f\ny(%g) = %.4f\n", u, wanted, sum);

    getch();
    return 0;
}

/*
Output

How many values (2 to 8)? 5
First x and the distance to the next: 1891 10
All y values: 46 66 81 93 101
Find y for x = 1895

       x        y   differences
    1891   46.000   20.000   -5.000    2.000   -3.000
    1901   66.000   15.000   -3.000   -1.000
    1911   81.000   12.000   -4.000
    1921   93.000    8.000
    1931  101.000

u = 0.400
y(1895) = 54.8528
*/
