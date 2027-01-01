/*******************************************************
 Statement - Disk scheduling: first come, first served
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

#define MAX 15

int main(void)
{
    int request[MAX], count, head, i, way, total = 0;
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
        scanf("%d", &request[i]);
    printf("The head is at: ");
    scanf("%d", &head);

    printf("\nFrom   To  Way\n");
    for (i = 0; i < count; i++)
    {
        way = abs(request[i] - head);
        printf("%4d %4d %4d\n", head, request[i], way);
        total = total + way;
        head = request[i];
    }
    printf("\nTotal head movement: %d cylinders\n", total);
    printf("Average per request: %.2f\n", (float)total / count);

    getch();
    return 0;
}

/*
Output

How many requests (1 to 15)? 8
Cylinders: 98 183 37 122 14 124 65 67
The head is at: 53

From   To  Way
  53   98   45
  98  183   85
 183   37  146
  37  122   85
 122   14  108
  14  124  110
 124   65   59
  65   67    2

Total head movement: 640 cylinders
Average per request: 80.00
*/
