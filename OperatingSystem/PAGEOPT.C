/*******************************************************
 Statement - Page replacement: optimal
             The page that is needed last makes room
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 20

int main(void)
{
    int pages[MAX], frame[MAX], count, frames;
    int i, j, k, place, latest, fault, faults = 0;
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
        frame[j] = -1;    /* empty */

    printf("\nPage   Frames\n");
    for (i = 0; i < count; i++)
    {
        fault = 1;
        for (j = 0; j < frames; j++)
            if (frame[j] == pages[i])
                fault = 0;

        if (fault)
        {
            place = 0;
            latest = -1;
            for (j = 0; j < frames; j++)
            {
                if (frame[j] == -1)
                {
                    place = j;
                    break;
                }
                /* When does the program need this page again? */
                for (k = i + 1; k < count; k++)
                    if (pages[k] == frame[j])
                        break;
                if (k > latest)
                {
                    latest = k;
                    place = j;
                }
            }
            frame[place] = pages[i];
            faults++;
        }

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
   4     2  4  3   fault
   2     2  4  3
   3     2  4  3
   0     2  0  3   fault
   3     2  0  3
   2     2  0  3

Page faults: 7 of 13
*/
