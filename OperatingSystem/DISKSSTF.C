/*******************************************************
 Statement - Disk scheduling: shortest seek time first
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

#define MAX 15

int main(void)
{
    int request[MAX], done[MAX], count, head;
    int i, step, nearest, way, total = 0;
    clrscr();

    printf("How many requests (1 to %d)? ", MAX);
    scanf("%d", &count);
    if (count < 1 || count > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }
    printf("Cylinders: ");
    for (i = 0; i < count; i++)
    {
        scanf("%d", &request[i]);
        done[i] = 0;
    }
    printf("The head is at: ");
    scanf("%d", &head);

    printf("\nFrom   To  Way\n");
    for (step = 0; step < count; step++)
    {
        nearest = -1;
        for (i = 0; i < count; i++)
            if (!done[i] && (nearest == -1 ||
                abs(request[i] - head) <
                abs(request[nearest] - head)))
                nearest = i;

        way = abs(request[nearest] - head);
        printf("%4d %4d %4d\n", head, request[nearest], way);
        total = total + way;
        head = request[nearest];
        done[nearest] = 1;
    }
    printf("\nTotal head movement: %d cylinders\n", total);

    getch();
    return 0;
}

/*
Output

How many requests (1 to 15)? 8
Cylinders: 98 183 37 122 14 124 65 67
The head is at: 53

From   To  Way
  53   65   12
  65   67    2
  67   37   30
  37   14   23
  14   98   84
  98  122   24
 122  124    2
 124  183   59

Total head movement: 236 cylinders
*/
