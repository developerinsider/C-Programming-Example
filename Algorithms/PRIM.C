/*******************************************************
 Statement - Prim's algorithm: a minimum spanning tree
             that grows from one point
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 10
#define NONE 9999

int main(void)
{
    int cost[MAX][MAX], price[MAX], from[MAX], done[MAX];
    int points, i, j, step, next, total = 0;
    clrscr();

    printf("How many points (1 to %d)? ", MAX);
    scanf("%d", &points);
    if (points < 1 || points > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }
    printf("Cost matrix, 0 means no edge:\n");
    for (i = 0; i < points; i++)
        for (j = 0; j < points; j++)
            scanf("%d", &cost[i][j]);

    for (i = 0; i < points; i++)
    {
        price[i] = NONE;    /* price to reach this point */
        from[i] = -1;
        done[i] = 0;
    }
    price[0] = 0;           /* we start at point 1 */

    printf("\n");
    for (step = 0; step < points; step++)
    {
        /* The point that is cheapest to reach */
        next = -1;
        for (i = 0; i < points; i++)
            if (!done[i] && (next == -1 || price[i] < price[next]))
                next = i;
        if (price[next] == NONE)
        {
            printf("The points are not all connected.\n");
            getch();
            return 0;
        }

        done[next] = 1;
        total = total + price[next];
        if (from[next] >= 0)
            printf("%d - %d  cost %d\n", from[next] + 1, next + 1,
                   price[next]);

        /* Can we reach the others more cheaply from here? */
        for (i = 0; i < points; i++)
        {
            if (cost[next][i] > 0 && !done[i] &&
                cost[next][i] < price[i])
            {
                price[i] = cost[next][i];
                from[i] = next;
            }
        }
    }
    printf("\nTotal cost: %d\n", total);

    getch();
    return 0;
}

/*
Output

How many points (1 to 10)? 5
Cost matrix, 0 means no edge:
0 2 4 6 0
2 0 3 0 5
4 3 0 0 7
6 0 0 0 9
0 5 7 9 0

1 - 2  cost 2
2 - 3  cost 3
2 - 5  cost 5
1 - 4  cost 6

Total cost: 16
*/
