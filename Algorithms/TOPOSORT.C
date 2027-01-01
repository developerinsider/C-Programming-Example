/*******************************************************
 Statement - Topological sort: an order in which
             every task comes after the ones it needs
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define TASKS 20
#define RULES 50

int main(void)
{
    int first[RULES], then[RULES], waits[TASKS + 1];
    int tasks, rules, i, next, done = 0;
    clrscr();

    printf("Tasks and rules: ");
    scanf("%d %d", &tasks, &rules);
    if (tasks < 1 || tasks > TASKS || rules < 0 || rules > RULES)
    {
        printf("Up to %d tasks and %d rules.\n", TASKS, RULES);
        getch();
        return 0;
    }

    for (i = 1; i <= tasks; i++)
        waits[i] = 0;
    printf("Each rule: first task, later task\n");
    for (i = 0; i < rules; i++)
    {
        scanf("%d %d", &first[i], &then[i]);
        waits[then[i]]++;    /* one more thing to wait for */
    }

    printf("\nOrder:");
    while (done < tasks)
    {
        /* A task that waits for nothing */
        for (next = 1; next <= tasks; next++)
            if (waits[next] == 0)
                break;
        if (next > tasks)
            break;           /* the rest waits for each other */

        printf(" %d", next);
        waits[next] = -1;    /* done */
        done++;
        for (i = 0; i < rules; i++)
            if (first[i] == next)
                waits[then[i]]--;
    }

    if (done < tasks)
        printf("\nStop: %d tasks wait for each other.",
               tasks - done);
    printf("\n");

    getch();
    return 0;
}

/*
Output

Tasks and rules: 6 6
Each rule: first task, later task
6 3
6 1
5 1
5 2
3 4
4 2

Order: 5 6 1 3 4 2
*/
