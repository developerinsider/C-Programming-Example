/*******************************************************
 Statement - CPU scheduling: round robin
             with arrival times and a queue
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 10

int queue[MAX], front = 0, ready = 0;

void put(int process)
{
    queue[(front + ready) % MAX] = process;
    ready++;
}

int take(void)
{
    int process = queue[front];
    front = (front + 1) % MAX;
    ready--;
    return process;
}

int main(void)
{
    int arrival[MAX], burst[MAX], left[MAX], end[MAX];
    int count, quantum, i, p, run, next = 0, finished = 0;
    int time = 0, waiting = 0, turnaround = 0;
    clrscr();

    printf("How many processes (1 to %d)? ", MAX);
    scanf("%d", &count);
    printf("Time quantum: ");
    scanf("%d", &quantum);
    if (count < 1 || count > MAX || quantum < 1)
    {
        printf("This does not work.\n");
        getch();
        return 0;
    }

    printf("Arrival time and burst time, first arrival first:\n");
    for (i = 0; i < count; i++)
    {
        printf("P%d: ", i + 1);
        scanf("%d %d", &arrival[i], &burst[i]);
        left[i] = burst[i];
    }

    printf("\nThe CPU works for:\n");
    while (finished < count)
    {
        if (ready == 0)    /* nobody is here, so the CPU waits */
        {
            if (time < arrival[next])
                time = arrival[next];
            put(next++);
        }
        p = take();
        run = left[p] < quantum ? left[p] : quantum;
        printf("P%d %d-%d  ", p + 1, time, time + run);
        time = time + run;
        left[p] = left[p] - run;

        /* New processes stand in front of the interrupted one */
        while (next < count && arrival[next] <= time)
            put(next++);
        if (left[p] > 0)
            put(p);
        else
        {
            end[p] = time;
            finished++;
        }
    }

    printf("\n\nProcess  Arrival  Burst  End  Turnaround  "
           "Waiting\n");
    for (i = 0; i < count; i++)
    {
        run = end[i] - arrival[i];
        printf("P%-6d %8d %6d %4d %11d %8d\n", i + 1, arrival[i],
               burst[i], end[i], run, run - burst[i]);
        turnaround = turnaround + run;
        waiting = waiting + run - burst[i];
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
Time quantum: 2
Arrival time and burst time, first arrival first:
P1: 0 5
P2: 1 4
P3: 2 2
P4: 4 1

The CPU works for:
P1 0-2  P2 2-4  P3 4-6  P1 6-8  P4 8-9  P2 9-11  P1 11-12

Process  Arrival  Burst  End  Turnaround  Waiting
P1             0      5   12          12        7
P2             1      4   11          10        6
P3             2      2    6           4        2
P4             4      1    9           5        4

Average turnaround time: 7.75
Average waiting time: 4.75
*/
