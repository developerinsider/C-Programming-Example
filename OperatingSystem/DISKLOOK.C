/*******************************************************
 Statement - Disk scheduling: LOOK and C-LOOK
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

#define MAX 15

int request[MAX], count, head, total;

/* Visits the requests with the numbers from first to last,
   upward or downward */
void visit(int first, int last)
{
    int i, step = first <= last ? 1 : -1;

    for (i = first; i != last + step; i = i + step)
    {
        printf(" -> %d", request[i]);
        total = total + abs(request[i] - head);
        head = request[i];
    }
}

int main(void)
{
    int start, i, j, value, above = 0;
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
    for (i = 0; i < count; i++)    /* into the sorted place */
    {
        scanf("%d", &value);
        for (j = i; j > 0 && request[j - 1] > value; j--)
            request[j] = request[j - 1];
        request[j] = value;
    }
    printf("The head is at: ");
    scanf("%d", &start);
    while (above < count && request[above] < start)
        above++;

    /* LOOK: up to the last request, then down again */
    printf("\nLOOK:\n%d", start);
    head = start;
    total = 0;
    if (above < count)
        visit(above, count - 1);
    if (above > 0)
        visit(above - 1, 0);
    printf("\nTotal head movement: %d cylinders\n", total);

    /* C-LOOK: up, then a jump to the lowest request */
    printf("\nC-LOOK:\n%d", start);
    head = start;
    total = 0;
    if (above < count)
        visit(above, count - 1);
    if (above > 0)
        visit(0, above - 1);
    printf("\nTotal head movement: %d cylinders\n", total);

    getch();
    return 0;
}

/*
Output

How many requests (1 to 15)? 8
Cylinders: 98 183 37 122 14 124 65 67
The head is at: 53

LOOK:
53 -> 65 -> 67 -> 98 -> 122 -> 124 -> 183 -> 37 -> 14
Total head movement: 299 cylinders

C-LOOK:
53 -> 65 -> 67 -> 98 -> 122 -> 124 -> 183 -> 14 -> 37
Total head movement: 322 cylinders
*/
