/*******************************************************
 Statement - CPU scheduling by priority
             with arrival times, without interruption
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 10

int main(void)
{
    int arrival[MAX], burst[MAX], priority[MAX], done[MAX];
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

    printf("Arrival time, burst time and priority (1 is the "
           "highest):\n");
    for (i = 0; i < count; i++)
    {
        printf("P%d: ", i + 1);
        scanf("%d %d %d", &arrival[i], &burst[i], &priority[i]);
        done[i] = 0;
    }

    printf("\nProcess  Priority  Start  End  Turnaround  "
           "Waiting\n");
    while (finished < count)
    {
        /* The most important of all that are here already */
        next = -1;
        for (i = 0; i < count; i++)
        {
            if (done[i] || arrival[i] > time)
                continue;
            if (next == -1 || priority[i] < priority[next])
                next = i;
        }
        if (next == -1)
        {
            time++;    /* nobody is here, so the CPU waits */
            continue;
        }

        printf("P%-6d %9d %6d %4d %11d %8d\n", next + 1,
               priority[next], time, time + burst[next],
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

How many processes (1 to 10)? 5
Arrival time, burst time and priority (1 is the highest):
P1: 0 10 3
P2: 0 1 1
P3: 0 2 4
P4: 0 1 5
P5: 0 5 2

Process  Priority  Start  End  Turnaround  Waiting
P2              1      0    1           1        0
P5              2      1    6           6        1
P1              3      6   16          16        6
P3              4     16   18          18       16
P4              5     18   19          19       18

Average turnaround time: 12.00
Average waiting time: 8.20
*/
