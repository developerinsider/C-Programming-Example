/*******************************************************
 Statement - Memory allocation with
             first fit, best fit and worst fit
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 10
#define FIRST 0
#define BEST 1
#define WORST 2

/* Returns the number of a free block, or -1 if none fits */
int find(int space[], int blocks, int size, int method)
{
    int i, found = -1;

    for (i = 0; i < blocks; i++)
    {
        if (space[i] < size)
            continue;
        if (found == -1)
            found = i;
        else if (method == BEST && space[i] < space[found])
            found = i;
        else if (method == WORST && space[i] > space[found])
            found = i;
    }
    return found;
}

int main(void)
{
    int block[MAX], size[MAX], space[MAX], place[3][MAX];
    int blocks, count, method, i, found;
    clrscr();

    printf("How many free blocks (1 to %d)? ", MAX);
    scanf("%d", &blocks);
    printf("How many processes (1 to %d)? ", MAX);
    scanf("%d", &count);
    if (blocks < 1 || blocks > MAX || count < 1 || count > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }
    printf("Size of each block in KB: ");
    for (i = 0; i < blocks; i++)
        scanf("%d", &block[i]);
    printf("Size of each process in KB: ");
    for (i = 0; i < count; i++)
        scanf("%d", &size[i]);

    for (method = FIRST; method <= WORST; method++)
    {
        /* Every method starts with the same free memory */
        for (i = 0; i < blocks; i++)
            space[i] = block[i];

        for (i = 0; i < count; i++)
        {
            found = find(space, blocks, size[i], method);
            place[method][i] = found + 1;
            if (found >= 0)
                space[found] = space[found] - size[i];
        }
    }

    printf("\nProcess  Size  First fit  Best fit  Worst fit\n");
    for (i = 0; i < count; i++)
    {
        printf("P%-6d %5d", i + 1, size[i]);
        for (method = FIRST; method <= WORST; method++)
        {
            if (place[method][i] > 0)
                printf("    block %d", place[method][i]);
            else
                printf("       none");
        }
        printf("\n");
    }

    getch();
    return 0;
}

/*
Output

How many free blocks (1 to 10)? 5
How many processes (1 to 10)? 4
Size of each block in KB: 100 500 200 300 600
Size of each process in KB: 212 417 112 426

Process  Size  First fit  Best fit  Worst fit
P1        212    block 2    block 4    block 5
P2        417    block 5    block 2    block 2
P3        112    block 2    block 3    block 5
P4        426       none    block 5       none
*/
