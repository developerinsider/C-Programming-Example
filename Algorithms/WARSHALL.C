/*******************************************************
 Statement - Warshall's algorithm: which points
             can be reached from which
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 10

int main(void)
{
    int reach[MAX][MAX], points, i, j, k;
    clrscr();

    printf("How many points (1 to %d)? ", MAX);
    scanf("%d", &points);
    if (points < 1 || points > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }
    printf("1 if an arrow goes from row to column, else 0:\n");
    for (i = 0; i < points; i++)
        for (j = 0; j < points; j++)
            scanf("%d", &reach[i][j]);

    /* From i to k and from k to j means from i to j */
    for (k = 0; k < points; k++)
        for (i = 0; i < points; i++)
            for (j = 0; j < points; j++)
                if (reach[i][k] && reach[k][j])
                    reach[i][j] = 1;

    printf("\nTransitive closure:\n");
    for (i = 0; i < points; i++)
    {
        for (j = 0; j < points; j++)
            printf("%d ", reach[i][j]);
        printf("\n");
    }

    printf("\n");
    for (i = 0; i < points; i++)
    {
        printf("From %d you can reach:", i + 1);
        for (j = k = 0; j < points; j++)
        {
            if (reach[i][j])
            {
                printf(" %d", j + 1);
                k++;
            }
        }
        printf(k ? "\n" : " nothing\n");
    }

    getch();
    return 0;
}

/*
Output

How many points (1 to 10)? 4
1 if an arrow goes from row to column, else 0:
0 1 0 0
0 0 0 1
0 0 0 0
1 0 1 0

Transitive closure:
1 1 1 1
1 1 1 1
0 0 0 0
1 1 1 1

From 1 you can reach: 1 2 3 4
From 2 you can reach: 1 2 3 4
From 3 you can reach: nothing
From 4 you can reach: 1 2 3 4
*/
