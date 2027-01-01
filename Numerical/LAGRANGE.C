/*******************************************************
 Statement - Lagrange interpolation:
             find a value between given points
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 10

int main(void)
{
    double x[MAX], y[MAX], wanted, part, sum = 0;
    int count, i, j;
    clrscr();

    printf("How many points (1 to %d)? ", MAX);
    scanf("%d", &count);
    if (count < 1 || count > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }
    printf("x and y of each point:\n");
    for (i = 0; i < count; i++)
    {
        scanf("%lf %lf", &x[i], &y[i]);
        for (j = 0; j < i; j++)
        {
            if (x[j] == x[i])
            {
                printf("Each x may appear only once.\n");
                getch();
                return 0;
            }
        }
    }
    printf("Find y for x = ");
    scanf("%lf", &wanted);

    printf("\n");
    for (i = 0; i < count; i++)
    {
        /* part is 1 at point i and 0 at all other points */
        part = 1;
        for (j = 0; j < count; j++)
            if (j != i)
                part = part * (wanted - x[j]) / (x[i] - x[j]);
        printf("%8.3f * %8.4f = %9.4f\n", y[i], part, y[i] * part);
        sum = sum + y[i] * part;
    }
    printf("\ny(%g) = %.4f\n", wanted, sum);

    getch();
    return 0;
}

/*
Output

How many points (1 to 10)? 4
x and y of each point:
5 12
6 13
9 14
11 16
Find y for x = 10

  12.000 *   0.1667 =    2.0000
  13.000 *  -0.3333 =   -4.3333
  14.000 *   0.8333 =   11.6667
  16.000 *   0.3333 =    5.3333

y(10) = 14.6667
*/
