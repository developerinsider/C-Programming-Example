/*******************************************************
 Statement - Page replacement: least recently used
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 20

int main(void)
{
    int pages[MAX], frame[MAX], used[MAX], count, frames;
    int i, j, place, fault, faults = 0;
    clrscr();

    printf("How many frames (1 to %d)? ", MAX);
    scanf("%d", &frames);
    printf("How many pages (1 to %d)? ", MAX);
    scanf("%d", &count);
    if (frames < 1 || frames > MAX || count < 1 || count > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }
    printf("Page numbers: ");
    for (i = 0; i < count; i++)
        scanf("%d", &pages[i]);
    for (j = 0; j < frames; j++)
    {
        frame[j] = -1;    /* empty */
        used[j] = -1;     /* and never used */
    }

    printf("\nPage   Frames\n");
    for (i = 0; i < count; i++)
    {
        /* The frame with this page, or the one that was not
           used for the longest time */
        fault = 1;
        place = 0;
        for (j = 0; j < frames; j++)
        {
            if (frame[j] == pages[i])
            {
                place = j;
                fault = 0;
                break;
            }
            if (used[j] < used[place])
                place = j;
        }
        frame[place] = pages[i];
        used[place] = i;
        faults = faults + fault;

        printf("%4d   ", pages[i]);
        for (j = 0; j < frames; j++)
        {
            if (frame[j] == -1)
                printf("  -");
            else
                printf("%3d", frame[j]);
        }
        printf(fault ? "   fault\n" : "\n");
    }
    printf("\nPage faults: %d of %d\n", faults, count);

    getch();
    return 0;
}

/*
Output

How many frames (1 to 20)? 3
How many pages (1 to 20)? 13
Page numbers: 7 0 1 2 0 3 0 4 2 3 0 3 2

Page   Frames
   7     7  -  -   fault
   0     7  0  -   fault
   1     7  0  1   fault
   2     2  0  1   fault
   0     2  0  1
   3     2  0  3   fault
   0     2  0  3
   4     4  0  3   fault
   2     4  0  2   fault
   3     4  3  2   fault
   0     0  3  2   fault
   3     0  3  2
   2     0  3  2

Page faults: 9 of 13
*/
