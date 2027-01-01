/*******************************************************
 Statement - Banker's algorithm: find a safe order
             for processes that share resources
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 10

int main(void)
{
    int has[MAX][MAX], needs[MAX][MAX], avail[MAX], done[MAX];
    int order[MAX], processes, types, i, j, most;
    int finished = 0, before;
    clrscr();

    printf("Processes and types of resources: ");
    scanf("%d %d", &processes, &types);
    if (processes < 1 || processes > MAX ||
        types < 1 || types > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }

    printf("For each process: allocation, then maximum\n");
    for (i = 0; i < processes; i++)
    {
        printf("P%d: ", i);
        for (j = 0; j < types; j++)
            scanf("%d", &has[i][j]);
        for (j = 0; j < types; j++)
        {
            scanf("%d", &most);
            needs[i][j] = most - has[i][j];
        }
        done[i] = 0;
    }
    printf("Available: ");
    for (j = 0; j < types; j++)
        scanf("%d", &avail[j]);

    printf("\n");
    do
    {
        before = finished;
        for (i = 0; i < processes; i++)
        {
            /* Is there enough for everything it still needs? */
            for (j = 0; j < types && needs[i][j] <= avail[j]; j++)
                ;
            if (done[i] || j < types)
                continue;

            /* It can finish, and then it gives everything back */
            printf("P%d needs", i);
            for (j = 0; j < types; j++)
            {
                printf(" %d", needs[i][j]);
                avail[j] = avail[j] + has[i][j];
            }
            printf(" and can finish. Available now:");
            for (j = 0; j < types; j++)
                printf(" %d", avail[j]);
            printf("\n");
            done[i] = 1;
            order[finished++] = i;
        }
    } while (finished > before && finished < processes);

    if (finished == processes)
    {
        printf("\nThe system is safe. Order:");
        for (i = 0; i < processes; i++)
            printf(" P%d", order[i]);
        printf("\n");
    }
    else
        printf("\nThe system is not safe. %d cannot finish.\n",
               processes - finished);

    getch();
    return 0;
}

/*
Output

Processes and types of resources: 5 3
For each process: allocation, then maximum
P0: 0 1 0  7 5 3
P1: 2 0 0  3 2 2
P2: 3 0 2  9 0 2
P3: 2 1 1  2 2 2
P4: 0 0 2  4 3 3
Available: 3 3 2

P1 needs 1 2 2 and can finish. Available now: 5 3 2
P3 needs 0 1 1 and can finish. Available now: 7 4 3
P4 needs 4 3 1 and can finish. Available now: 7 4 5
P0 needs 7 4 3 and can finish. Available now: 7 5 5
P2 needs 6 0 0 and can finish. Available now: 10 5 7

The system is safe. Order: P1 P3 P4 P0 P2
*/
