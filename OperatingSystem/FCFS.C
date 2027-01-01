/*******************************************************
 Statement - CPU scheduling: first come, first served
             with arrival times
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 10

struct process
{
    int id, arrival, burst;
};

int main(void)
{
    struct process list[MAX], p;
    int count, i, j, start, end = 0;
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
        scanf("%d %d", &p.arrival, &p.burst);
        p.id = i + 1;

        /* Who arrives first stands first in the list */
        for (j = i; j > 0 && list[j - 1].arrival > p.arrival; j--)
            list[j] = list[j - 1];
        list[j] = p;
    }

    printf("\nProcess  Arrival  Burst  Start  End  Turnaround  "
           "Waiting\n");
    for (i = 0; i < count; i++)
    {
        p = list[i];
        start = end > p.arrival ? end : p.arrival;
        end = start + p.burst;
        printf("P%-6d %8d %6d %6d %4d %11d %8d\n", p.id, p.arrival,
               p.burst, start, end, end - p.arrival,
               start - p.arrival);
        turnaround = turnaround + end - p.arrival;
        waiting = waiting + start - p.arrival;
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
P1: 0 5
P2: 1 3
P3: 2 8
P4: 3 6

Process  Arrival  Burst  Start  End  Turnaround  Waiting
P1             0      5      0    5           5        0
P2             1      3      5    8           7        4
P3             2      8      8   16          14        6
P4             3      6     16   22          19       13

Average turnaround time: 11.25
Average waiting time: 5.75
*/
