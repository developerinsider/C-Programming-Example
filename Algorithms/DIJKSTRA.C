/*******************************************************
 Statement - Dijkstra's algorithm: the shortest way
             from one point to all others
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 10
#define NONE 9999

int before[MAX];

/* Prints the way to a point, beginning at the start */
void way(int point)
{
    if (before[point] >= 0)
    {
        way(before[point]);
        printf(" -> ");
    }
    printf("%d", point + 1);
}

int main(void)
{
    int length[MAX][MAX], distance[MAX], done[MAX];
    int points, start, i, j, step, next, new_distance;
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
        for (j = 0; j < points; j++)
            scanf("%d", &length[i][j]);
    printf("Start at point: ");
    scanf("%d", &start);
    start--;
    if (start < 0 || start >= points)
    {
        printf("There is no such point.\n");
        getch();
        return 0;
    }

    for (i = 0; i < points; i++)
    {
        distance[i] = NONE;
        before[i] = -1;
        done[i] = 0;
    }
    distance[start] = 0;

    for (step = 0; step < points; step++)
    {
        /* The nearest point that is not done yet */
        next = -1;
        for (i = 0; i < points; i++)
            if (!done[i] && distance[i] < NONE &&
                (next == -1 || distance[i] < distance[next]))
                next = i;
        if (next == -1)
            break;    /* the rest cannot be reached */
        done[next] = 1;

        /* Is the way through this point shorter? */
        for (i = 0; i < points; i++)
        {
            new_distance = distance[next] + length[next][i];
            if (length[next][i] > 0 && new_distance < distance[i])
            {
                distance[i] = new_distance;
                before[i] = next;
            }
        }
    }

    printf("\nTo   Distance   Way\n");
    for (i = 0; i < points; i++)
    {
        if (distance[i] == NONE)
            printf("%2d   no way\n", i + 1);
        else
        {
            printf("%2d   %8d   ", i + 1, distance[i]);
            way(i);
            printf("\n");
        }
    }

    getch();
    return 0;
}

/*
Output

How many points (1 to 10)? 5
Length of each road, 0 means no road:
0 10 0 30 100
0 0 50 0 0
0 0 0 0 10
0 0 20 0 60
0 0 0 0 0
Start at point: 1

To   Distance   Way
 1          0   1
 2         10   1 -> 2
 3         50   1 -> 4 -> 3
 4         30   1 -> 4
 5         60   1 -> 4 -> 3 -> 5
*/
