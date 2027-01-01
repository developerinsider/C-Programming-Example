/*******************************************************
 Statement - Disk scheduling: SCAN, the elevator method
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

#define MAX 15

int head, total = 0;

void go(int cylinder)
{
    int way = abs(cylinder - head);
    printf("%4d %4d %4d\n", head, cylinder, way);
    total = total + way;
    head = cylinder;
}

int main(void)
{
    int request[MAX], count, cylinders, up, i, j, value, above;
    clrscr();

    printf("Cylinders of the disk: ");
    scanf("%d", &cylinders);
    printf("How many requests (1 to %d)? ", MAX);
    scanf("%d", &count);
    if (count < 1 || count > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }

    /* Put every request into its sorted place */
    printf("Requests: ");
    for (i = 0; i < count; i++)
    {
        scanf("%d", &value);
        for (j = i; j > 0 && request[j - 1] > value; j--)
            request[j] = request[j - 1];
        request[j] = value;
    }
    printf("The head is at: ");
    scanf("%d", &head);
    printf("First up (1) or down (0)? ");
    scanf("%d", &up);

    /* The first request above the head */
    above = 0;
    while (above < count && (request[above] < head ||
                             (!up && request[above] == head)))
        above++;

    printf("\nFrom   To  Way\n");
    if (up)
    {
        for (i = above; i < count; i++)
            go(request[i]);
        if (above > 0)
            go(cylinders - 1);    /* to the end, then back */
        for (i = above - 1; i >= 0; i--)
            go(request[i]);
    }
    else
    {
        for (i = above - 1; i >= 0; i--)
            go(request[i]);
        if (above < count)
            go(0);                /* to the start, then back */
        for (i = above; i < count; i++)
            go(request[i]);
    }
    printf("\nTotal head movement: %d cylinders\n", total);

    getch();
    return 0;
}

/*
Output

Cylinders of the disk: 200
How many requests (1 to 15)? 8
Requests: 98 183 37 122 14 124 65 67
The head is at: 53
First up (1) or down (0)? 0

From   To  Way
  53   37   16
  37   14   23
  14    0   14
   0   65   65
  65   67    2
  67   98   31
  98  122   24
 122  124    2
 124  183   59

Total head movement: 236 cylinders
*/
