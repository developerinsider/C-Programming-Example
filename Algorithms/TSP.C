/*******************************************************
 Statement - Travelling salesman: the shortest round trip
             found by trying all ways
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 9

int cost[MAX][MAX], cities;
int way[MAX], best[MAX], visited[MAX];
int shortest = 32000;
long trips = 0;

/* place says how many cities are on the way already */
void search(int place, int length)
{
    int next, i;

    if (length >= shortest)
        return;             /* longer than the best one already */
    if (place == cities)
    {
        trips++;
        length = length + cost[way[place - 1]][0];
        if (length < shortest)
        {
            shortest = length;
            for (i = 0; i < cities; i++)
                best[i] = way[i];
        }
        return;
    }
    for (next = 1; next < cities; next++)
    {
        if (!visited[next])
        {
            visited[next] = 1;
            way[place] = next;
            search(place + 1, length + cost[way[place - 1]][next]);
            visited[next] = 0;
        }
    }
}

int main(void)
{
    int i, j;
    clrscr();

    printf("How many cities (2 to %d)? ", MAX);
    scanf("%d", &cities);
    if (cities < 2 || cities > MAX)
    {
        printf("Please enter 2 to %d.\n", MAX);
        getch();
        return 0;
    }
    printf("Distance from each city to each other:\n");
    for (i = 0; i < cities; i++)
        for (j = 0; j < cities; j++)
            scanf("%d", &cost[i][j]);

    way[0] = 0;             /* every trip begins in city 1 */
    search(1, 0);

    printf("\nShortest trip:");
    for (i = 0; i < cities; i++)
        printf(" %d ->", best[i] + 1);
    printf(" 1\nLength: %d\n", shortest);
    printf("Complete trips tried: %ld\n", trips);

    getch();
    return 0;
}

/*
Output

How many cities (2 to 9)? 4
Distance from each city to each other:
0 10 15 20
10 0 35 25
15 35 0 30
20 25 30 0

Shortest trip: 1 -> 2 -> 4 -> 3 -> 1
Length: 80
Complete trips tried: 4
*/
