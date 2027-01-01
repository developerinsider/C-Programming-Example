/*******************************************************
 Statement - 0/1 knapsack with dynamic programming
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define ITEMS 10
#define ROOM 50

int main(void)
{
    int weight[ITEMS + 1], value[ITEMS + 1];
    int best[ITEMS + 1][ROOM + 1];
    int items, room, i, w, with;
    clrscr();

    printf("How many items (1 to %d)? ", ITEMS);
    scanf("%d", &items);
    printf("The bag carries (1 to %d)? ", ROOM);
    scanf("%d", &room);
    if (items < 1 || items > ITEMS || room < 1 || room > ROOM)
    {
        printf("This does not work.\n");
        getch();
        return 0;
    }
    printf("Weight and value:\n");
    for (i = 1; i <= items; i++)
    {
        printf("Item %d: ", i);
        scanf("%d %d", &weight[i], &value[i]);
    }

    /* best[i][w]: the most value with the first i items
       and a bag that carries w */
    for (w = 0; w <= room; w++)
        best[0][w] = 0;
    for (i = 1; i <= items; i++)
    {
        for (w = 0; w <= room; w++)
        {
            best[i][w] = best[i - 1][w];    /* leave it here */
            if (weight[i] <= w)
            {
                with = best[i - 1][w - weight[i]] + value[i];
                if (with > best[i][w])
                    best[i][w] = with;      /* take it */
            }
        }
    }

    if (room <= 15)    /* more does not fit on the screen */
    {
        printf("\n");
        for (i = 0; i <= items; i++)
        {
            printf("%d items:", i);
            for (w = 0; w <= room; w++)
                printf("%4d", best[i][w]);
            printf("\n");
        }
    }
    printf("\nBest value: %d\nTake item:", best[items][room]);

    /* Go back: a new value means that the item was taken */
    w = room;
    for (i = items; i > 0; i--)
    {
        if (best[i][w] != best[i - 1][w])
        {
            printf(" %d", i);
            w = w - weight[i];
        }
    }
    printf("\n");

    getch();
    return 0;
}

/*
Output

How many items (1 to 10)? 4
The bag carries (1 to 50)? 8
Weight and value:
Item 1: 3 2
Item 2: 4 3
Item 3: 6 1
Item 4: 5 4

0 items:   0   0   0   0   0   0   0   0   0
1 items:   0   0   0   2   2   2   2   2   2
2 items:   0   0   0   2   3   3   3   5   5
3 items:   0   0   0   2   3   3   3   5   5
4 items:   0   0   0   2   3   4   4   5   6

Best value: 6
Take item: 4 1
*/
