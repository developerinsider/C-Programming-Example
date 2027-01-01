/*******************************************************
 Statement - Floyd's algorithm: the shortest ways
             between all points
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 10
#define NONE 9999

int main(void)
{
    int d[MAX][MAX], points, i, j, k;
    clrscr();

    printf("How many points (1 to %d)? ", MAX);
    scanf("%d", &points);
    if (points < 1 || points > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }
    printf("Length of each road, 0 means no road:\n");
    for (i = 0; i < points; i++)
    {
        for (j = 0; j < points; j++)
        {
            scanf("%d", &d[i][j]);
            if (d[i][j] == 0 && i != j)
                d[i][j] = NONE;
        }
    }

    /* Is the way from i to j shorter if it goes through k? */
    for (k = 0; k < points; k++)
        for (i = 0; i < points; i++)
            for (j = 0; j < points; j++)
                if (d[i][k] + d[k][j] < d[i][j])
                    d[i][j] = d[i][k] + d[k][j];

    printf("\nShortest distances:\n");
    for (i = 0; i < points; i++)
    {
        for (j = 0; j < points; j++)
        {
            if (d[i][j] >= NONE)
                printf("    -");
            else
                printf("%5d", d[i][j]);
        }
        printf("\n");
    }

    getch();
    return 0;
}

/*
Output

How many points (1 to 10)? 4
Length of each road, 0 means no road:
0 3 0 7
8 0 2 0
5 0 0 1
2 0 0 0

Shortest distances:
    0    3    5    6
    5    0    2    3
    3    6    0    1
    2    5    7    0
*/
