/*******************************************************
 Statement - CPU scheduling: shortest remaining time first
             (shortest job first with interruption)
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 10

int main(void)
{
    int arrival[MAX], burst[MAX], left[MAX], end[MAX];
    int count, i, next, running = -2, finished = 0, time = 0;
    int waiting = 0, turnaround = 0, turn;
    clrscr();

    printf("How many processes (1 to %d)? ", MAX);
    scanf("%d", &count);
    if (count < 1 || count > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }
    printf("Arrival time and burst time:\n");
    for (i = 0; i < count; i++)
    {
        printf("P%d: ", i + 1);
        scanf("%d %d", &arrival[i], &burst[i]);
        left[i] = burst[i];
    }

    printf("\nThe CPU works for:\n");
    while (finished < count)
    {
        /* Who is here and needs the least time from now on?
           On a tie, the running process goes on. */
        next = -1;
        for (i = 0; i < count; i++)
        {
            if (left[i] == 0 || arrival[i] > time)
                continue;
            if (next == -1 || left[i] < left[next] ||
                (left[i] == left[next] && i == running))
                next = i;
        }
        if (next != running)
        {
            if (next == -1)
                printf("%d: nobody  ", time);
            else
                printf("%d: P%d  ", time, next + 1);
            running = next;
        }
        time++;
        if (next >= 0 && --left[next] == 0)
        {
            end[next] = time;
            finished++;
        }
    }

    printf("%d: end\n\nProcess  Arrival  Burst  End  Turnaround  "
           "Waiting\n", time);
    for (i = 0; i < count; i++)
    {
        turn = end[i] - arrival[i];
        printf("P%-6d %8d %6d %4d %11d %8d\n", i + 1, arrival[i],
               burst[i], end[i], turn, turn - burst[i]);
        turnaround = turnaround + turn;
        waiting = waiting + turn - burst[i];
    }
    printf("\nAverage turnaround time: %.2f\n",
           (float)turnaround / count);
    printf("Average waiting time: %.2f\n", (float)waiting / count);

    getch();
    return 0;
}

/*
Output

How many processes (1 to 10)? 4
Arrival time and burst time:
P1: 0 8
P2: 1 4
P3: 2 9
P4: 3 5

The CPU works for:
0: P1  1: P2  5: P4  10: P1  17: P3  26: end

Process  Arrival  Burst  End  Turnaround  Waiting
P1             0      8   17          17        9
P2             1      4    5           4        0
P3             2      9   26          24       15
P4             3      5   10           7        2

Average turnaround time: 13.00
Average waiting time: 6.50
*/
