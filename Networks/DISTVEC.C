/*******************************************************
 Statement - Distance vector routing:
             each router learns from its neighbors
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 8
#define NONE 999

int main(void)
{
    int link[MAX][MAX], distance[MAX][MAX], next[MAX][MAX];
    int old[MAX][MAX], routers, i, j, k, changed, round = 0;
    clrscr();

    printf("How many routers (2 to %d)? ", MAX);
    scanf("%d", &routers);
    if (routers < 2 || routers > MAX)
    {
        printf("Please enter 2 to %d.\n", MAX);
        getch();
        return 0;
    }
    printf("Cost of each link, 0 means no link:\n");
    for (i = 0; i < routers; i++)
    {
        for (j = 0; j < routers; j++)
        {
            scanf("%d", &link[i][j]);
            distance[i][j] = i == j ? 0 :
                             link[i][j] > 0 ? link[i][j] : NONE;
            next[i][j] = j;
        }
    }

    do
    {
        /* Everybody sends the table of the last round */
        for (i = 0; i < routers; i++)
            for (j = 0; j < routers; j++)
                old[i][j] = distance[i][j];
        changed = 0;
        for (i = 0; i < routers; i++)
            for (k = 0; k < routers; k++)
                for (j = 0; j < routers && link[i][k] > 0; j++)
                    if (link[i][k] + old[k][j] < distance[i][j])
                    {
                        distance[i][j] = link[i][k] + old[k][j];
                        next[i][j] = k;
                        changed++;
                    }
        round++;
        printf("Round %d: %d changes\n", round, changed);
    } while (changed > 0);

    printf("\nDistance, and the next router:\nFrom");
    for (j = 0; j < routers; j++)
        printf("    to %c", 'A' + j);
    printf("\n");
    for (i = 0; i < routers; i++)
    {
        printf("%4c", 'A' + i);
        for (j = 0; j < routers; j++)
        {
            if (i == j)
                printf("       -");
            else if (distance[i][j] == NONE)
                printf("    none");
            else
                printf("%6d %c", distance[i][j], 'A' + next[i][j]);
        }
        printf("\n");
    }

    getch();
    return 0;
}

/*
Output

How many routers (2 to 8)? 4
Cost of each link, 0 means no link:
0 1 5 0
1 0 2 7
5 2 0 1
0 7 1 0
Round 1: 8 changes
Round 2: 2 changes
Round 3: 0 changes

Distance, and the next router:
From    to A    to B    to C    to D
   A       -     1 B     3 B     4 B
   B     1 A       -     2 C     3 C
   C     3 B     2 B       -     1 D
   D     4 C     3 C     1 C       -
*/
