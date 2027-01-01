/*******************************************************
 Statement - Depth first search (DFS) in a graph
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 10

int edge[MAX][MAX], seen[MAX], points;

/* Goes on from this point as deep as possible */
void visit(int point, int depth)
{
    int next;

    seen[point] = 1;
    printf("%*d\n", 3 * depth + 3, point + 1);
    for (next = 0; next < points; next++)
        if (edge[point][next] && !seen[next])
            visit(next, depth + 1);
}

int main(void)
{
    int start, i, j;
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

    printf("\n");
    visit(start - 1, 0);

    for (i = 0; i < points; i++)
        if (!seen[i])
            printf("%3d is not reachable\n", i + 1);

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

  1
     2
        4
        5
           6
              3
  7 is not reachable
*/
