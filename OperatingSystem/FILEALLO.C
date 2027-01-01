/*******************************************************
 Statement - File allocation: contiguous,
             linked and indexed
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define DISK 20

int main(void)
{
    int taken[DISK], list[DISK];
    int count, length, i, block, room = 0, found = 0;
    clrscr();

    for (i = 0; i < DISK; i++)
        taken[i] = 0;
    printf("How many blocks are taken (0 to %d)? ", DISK);
    scanf("%d", &count);
    printf("Which ones (0 to %d)? ", DISK - 1);
    for (i = 0; i < count; i++)
    {
        scanf("%d", &block);
        if (block >= 0 && block < DISK)
            taken[block] = 1;
    }
    printf("Blocks for the new file: ");
    scanf("%d", &length);

    printf("\nDisk: ");
    for (i = 0; i < DISK; i++)
    {
        printf(taken[i] ? "#" : ".");
        if (!taken[i])
            list[found++] = i;    /* all free blocks */
    }

    /* Contiguous: free blocks that stand side by side */
    for (i = 0; i < DISK && room < length; i++)
        room = taken[i] ? 0 : room + 1;
    printf("\n\nContiguous: ");
    if (length > 0 && room == length)
        printf("blocks %d to %d\n", i - length, i - 1);
    else
        printf("no gap is long enough\n");

    /* Linked: any free blocks, each one knows the next */
    printf("Linked:     ");
    if (length > 0 && length <= found)
    {
        for (i = 0; i < length; i++)
            printf("%d -> ", list[i]);
        printf("end\n");
    }
    else
        printf("not enough free blocks\n");

    /* Indexed: one more block holds the list of the others */
    printf("Indexed:    ");
    if (length > 0 && length < found)
    {
        printf("index block %d has", list[0]);
        for (i = 1; i <= length; i++)
            printf(" %d", list[i]);
        printf("\n");
    }
    else
        printf("not enough free blocks\n");

    getch();
    return 0;
}

/*
Output

How many blocks are taken (0 to 20)? 7
Which ones (0 to 19)? 2 3 7 8 9 13 14
Blocks for the new file: 4

Disk: ..##...###...##.....

Contiguous: blocks 15 to 18
Linked:     0 -> 1 -> 4 -> 5 -> end
Indexed:    index block 0 has 1 4 5 6
*/
