/*******************************************************
 Statement - CPU scheduling: shortest job first
             with arrival times, without interruption
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 10

int main(void)
{
    int arrival[MAX], burst[MAX], done[MAX];
    int count, i, next, finished = 0, time = 0;
    int waiting = 0, turnaround = 0;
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
        done[i] = 0;
    }

    printf("\nProcess  Arrival  Burst  Start  End  Turnaround  "
           "Waiting\n");
    while (finished < count)
    {
        /* The shortest job of all that are here already */
        next = -1;
        for (i = 0; i < count; i++)
        {
            if (done[i] || arrival[i] > time)
                continue;
            if (next == -1 || burst[i] < burst[next])
                next = i;
        }
        if (next == -1)
        {
            time++;    /* nobody is here, so the CPU waits */
            continue;
        }

        printf("P%-6d %8d %6d %6d %4d %11d %8d\n", next + 1,
               arrival[next], burst[next], time, time + burst[next],
               time + burst[next] - arrival[next],
               time - arrival[next]);
        waiting = waiting + time - arrival[next];
        time = time + burst[next];
        turnaround = turnaround + time - arrival[next];
        done[next] = 1;
        finished++;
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
P1: 0 7
P2: 2 4
P3: 4 1
P4: 5 4

Process  Arrival  Burst  Start  End  Turnaround  Waiting
P1             0      7      0    7           7        0
P3             4      1      7    8           4        3
P2             2      4      8   12          10        6
P4             5      4     12   16          11        7

Average turnaround time: 8.00
Average waiting time: 4.00
*/
