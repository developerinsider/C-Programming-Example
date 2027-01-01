/*******************************************************
 Statement - Breadth first search (BFS) in a graph
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 10

int main(void)
{
    int edge[MAX][MAX], queue[MAX], level[MAX];
    int points, start, i, j, front = 0, rear = 0;
    clrscr();

    printf("How many points (1 to %d)? ", MAX);
    scanf("%d", &points);
    if (points < 1 || points > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }
    printf("Matrix, 1 means that there is an edge:\n");
    for (i = 0; i < points; i++)
        for (j = 0; j < points; j++)
            scanf("%d", &edge[i][j]);
    printf("Start at point: ");
    scanf("%d", &start);
    if (start < 1 || start > points)
    {
        printf("There is no such point.\n");
        getch();
        return 0;
    }

    for (i = 0; i < points; i++)
        level[i] = -1;    /* not seen yet */
    queue[rear++] = start - 1;
    level[start - 1] = 0;

    printf("\nPoint  Edges from the start\n");
    while (front < rear)
    {
        i = queue[front++];
        printf("%5d  %d\n", i + 1, level[i]);

        /* All new neighbors join the queue */
        for (j = 0; j < points; j++)
        {
            if (edge[i][j] && level[j] == -1)
            {
                level[j] = level[i] + 1;
                queue[rear++] = j;
            }
        }
    }
    for (i = 0; i < points; i++)
        if (level[i] == -1)
            printf("%5d  not reachable\n", i + 1);

    getch();
    return 0;
}

/*
Output

How many points (1 to 10)? 7
Matrix, 1 means that there is an edge:
0 1 1 0 0 0 0
1 0 0 1 1 0 0
1 0 0 0 0 1 0
0 1 0 0 0 0 0
0 1 0 0 0 1 0
0 0 1 0 1 0 0
0 0 0 0 0 0 0
Start at point: 1

Point  Edges from the start
    1  0
    2  1
    3  1
    4  2
    5  2
    6  2
    7  not reachable
*/
