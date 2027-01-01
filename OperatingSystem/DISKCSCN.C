/*******************************************************
 Statement - Disk scheduling: C-SCAN
             The head serves requests only on its way up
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
    int request[MAX], count, cylinders, i, j, value, above;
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

    /* The first request that is not below the head */
    above = 0;
    while (above < count && request[above] < head)
        above++;

    printf("\nFrom   To  Way\n");
    for (i = above; i < count; i++)
        go(request[i]);
    if (above > 0)
    {
        go(cylinders - 1);
        go(0);    /* straight back, without serving anyone */
        for (i = 0; i < above; i++)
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

From   To  Way
  53   65   12
  65   67    2
  67   98   31
  98  122   24
 122  124    2
 124  183   59
 183  199   16
 199    0  199
   0   14   14
  14   37   23

Total head movement: 382 cylinders
*/
