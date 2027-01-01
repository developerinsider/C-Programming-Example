/*******************************************************
 Statement - Kruskal's algorithm: connect all points
             as cheaply as possible
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define POINTS 20
#define EDGES 50

struct edge
{
    int from, to, cost;
};

int parent[POINTS + 1];

/* Every group of connected points has one leader */
int leader(int point)
{
    while (parent[point] != point)
        point = parent[point];
    return point;
}

int main(void)
{
    struct edge list[EDGES], e;
    int points, edges, i, j, a, b, used = 0, total = 0;
    clrscr();

    printf("Points and edges: ");
    scanf("%d %d", &points, &edges);
    if (points < 1 || points > POINTS || edges < 1 || edges > EDGES)
    {
        printf("Up to %d points and %d edges.\n", POINTS, EDGES);
        getch();
        return 0;
    }

    /* Put each edge into its place, the cheapest first */
    printf("Each edge: from, to, cost\n");
    for (i = 0; i < edges; i++)
    {
        scanf("%d %d %d", &e.from, &e.to, &e.cost);
        for (j = i; j > 0 && list[j - 1].cost > e.cost; j--)
            list[j] = list[j - 1];
        list[j] = e;
    }
    for (i = 1; i <= points; i++)
        parent[i] = i;

    printf("\n");
    for (i = 0; i < edges && used < points - 1; i++)
    {
        e = list[i];
        a = leader(e.from);
        b = leader(e.to);
        printf("%d - %d  cost %2d  ", e.from, e.to, e.cost);
        if (a == b)
            printf("would close a circle\n");
        else
        {
            printf("taken\n");
            parent[b] = a;
            total = total + e.cost;
            used++;
        }
    }

    if (used == points - 1)
        printf("\nTotal cost: %d\n", total);
    else
        printf("\nThe points are not all connected.\n");

    getch();
    return 0;
}

/*
Output

Points and edges: 5 7
Each edge: from, to, cost
1 2 2
1 3 4
1 4 6
2 3 3
2 5 5
3 5 7
4 5 9

1 - 2  cost  2  taken
2 - 3  cost  3  taken
1 - 3  cost  4  would close a circle
2 - 5  cost  5  taken
1 - 4  cost  6  taken

Total cost: 16
*/
