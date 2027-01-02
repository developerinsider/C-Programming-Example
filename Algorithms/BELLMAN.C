/*******************************************************
 Statement - Bellman-Ford: shortest ways, also with
             negative costs
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define POINTS 20
#define EDGES 50
#define NONE 30000

int main(void)
{
    int from[EDGES], to[EDGES], cost[EDGES];
    int distance[POINTS + 1], before[POINTS + 1];
    int points, edges, start, i, round, changed = 1;
    clrscr();

    printf("Points, edges and start: ");
    scanf("%d %d %d", &points, &edges, &start);
    if (points < 1 || points > POINTS || edges < 1 ||
        edges > EDGES || start < 1 || start > points)
    {
        printf("Up to %d points and %d edges.\n", POINTS, EDGES);
        getch();
        return 0;
    }
    printf("Each edge: from, to, cost\n");
    for (i = 0; i < edges; i++)
        scanf("%d %d %d", &from[i], &to[i], &cost[i]);

    for (i = 1; i <= points; i++)
    {
        distance[i] = NONE;
        before[i] = 0;
    }
    distance[start] = 0;

    /* Use every edge, and repeat until nothing gets better */
    for (round = 1; round <= points && changed; round++)
    {
        changed = 0;
        for (i = 0; i < edges; i++)
        {
            if (distance[from[i]] != NONE &&
                distance[from[i]] + cost[i] < distance[to[i]])
            {
                distance[to[i]] = distance[from[i]] + cost[i];
                before[to[i]] = from[i];
                changed = 1;
            }
        }
    }

    /* Without a negative circle, the last round changes nothing */
    if (changed)
    {
        printf("\nThere is a circle that gets cheaper forever.\n");
        getch();
        return 0;
    }
    printf("\nTo  Distance  Comes from\n");
    for (i = 1; i <= points; i++)
    {
        if (distance[i] == NONE)
            printf("%2d    no way\n", i);
        else if (i == start)
            printf("%2d %9d  start\n", i, distance[i]);
        else
            printf("%2d %9d  %d\n", i, distance[i], before[i]);
    }

    getch();
    return 0;
}

/*
Output

Points, edges and start: 5 8 1
Each edge: from, to, cost
1 2 6
1 3 7
2 4 5
3 4 -3
2 5 -4
4 2 -2
5 4 7
3 5 9

To  Distance  Comes from
 1         0  start
 2         2  4
 3         7  1
 4         4  3
 5        -2  2
*/
