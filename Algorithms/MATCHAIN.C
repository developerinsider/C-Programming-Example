/*******************************************************
 Statement - Matrix chain: where to put the brackets
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 10

long cost[MAX + 1][MAX + 1];
int cut[MAX + 1][MAX + 1];

/* Prints the best way to multiply the matrices from i to j */
void show(int i, int j)
{
    if (i == j)
    {
        printf("M%d", i);
        return;
    }
    printf("(");
    show(i, cut[i][j]);
    printf(" x ");
    show(cut[i][j] + 1, j);
    printf(")");
}

int main(void)
{
    long size[MAX + 1], c, simple = 0;
    int n, i, j, k, length;
    clrscr();

    printf("How many matrices (2 to %d)? ", MAX);
    scanf("%d", &n);
    if (n < 2 || n > MAX)
    {
        printf("Please enter 2 to %d.\n", MAX);
        getch();
        return 0;
    }
    printf("Rows of the first one, then all columns: ");
    for (i = 0; i <= n; i++)
        scanf("%ld", &size[i]);

    for (i = 1; i <= n; i++)
        cost[i][i] = 0;
    for (length = 2; length <= n; length++)
    {
        for (i = 1; i + length - 1 <= n; i++)
        {
            j = i + length - 1;
            cost[i][j] = -1;
            for (k = i; k < j; k++)    /* try every last cut */
            {
                c = cost[i][k] + cost[k + 1][j]
                  + size[i - 1] * size[k] * size[j];
                if (cost[i][j] == -1 || c < cost[i][j])
                {
                    cost[i][j] = c;
                    cut[i][j] = k;
                }
            }
        }
    }

    printf("\nBest order: ");
    show(1, n);
    printf("\nMultiplications: %ld\n", cost[1][n]);
    for (i = 2; i <= n; i++)
        simple = simple + size[0] * size[i - 1] * size[i];
    printf("From left to right: %ld\n", simple);

    getch();
    return 0;
}

/*
Output

How many matrices (2 to 10)? 4
Rows of the first one, then all columns: 10 30 5 60 10

Best order: ((M1 x M2) x (M3 x M4))
Multiplications: 5000
From left to right: 10500
*/
