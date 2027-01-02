/*******************************************************
 Statement - Graph coloring with backtracking
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 10

int edge[MAX][MAX], color[MAX], points;

/* Has a neighbor this color already? */
int allowed(int point, int wanted)
{
    int i;
    for (i = 0; i < points; i++)
        if (edge[point][i] && color[i] == wanted)
            return 0;
    return 1;
}

/* Colors this point and all points after it */
int paint(int point, int colors)
{
    int c;

    if (point == points)
        return 1;
    for (c = 1; c <= colors; c++)
    {
        if (allowed(point, c))
        {
            color[point] = c;
            if (paint(point + 1, colors))
                return 1;
            color[point] = 0;    /* take it back */
        }
    }
    return 0;
}

int main(void)
{
    int i, j, colors = 1;
    clrscr();

    printf("How many points (1 to %d)? ", MAX);
    scanf("%d", &points);
    if (points < 1 || points > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }
    printf("Matrix, 1 means that two points are neighbors:\n");
    for (i = 0; i < points; i++)
        for (j = 0; j < points; j++)
            scanf("%d", &edge[i][j]);
    for (i = 0; i < points; i++)
        edge[i][i] = 0;

    printf("\n");
    while (!paint(0, colors))
    {
        printf("%d color%s: not possible\n", colors,
               colors == 1 ? "" : "s");
        colors++;
    }
    printf("%d color%s: possible\n\n", colors,
           colors == 1 ? "" : "s");
    for (i = 0; i < points; i++)
        printf("Point %d gets color %d\n", i + 1, color[i]);

    getch();
    return 0;
}

/*
Output

How many points (1 to 10)? 5
Matrix, 1 means that two points are neighbors:
0 1 1 0 1
1 0 1 1 0
1 1 0 1 1
0 1 1 0 1
1 0 1 1 0

1 color: not possible
2 colors: not possible
3 colors: possible

Point 1 gets color 1
Point 2 gets color 2
Point 3 gets color 3
Point 4 gets color 1
Point 5 gets color 2
*/
