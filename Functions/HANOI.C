/*******************************************************
 Statement - Solve the Tower of Hanoi with recursion
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int moves = 0;

void move(int disks, char from, char to, char spare);

int main(void)
{
    int disks;
    clrscr();

    printf("How many disks (1 to 10)? ");
    scanf("%d", &disks);

    if (disks < 1 || disks > 10)
    {
        printf("Please enter 1 to 10.\n");
        getch();
        return 0;
    }

    move(disks, 'A', 'C', 'B');
    printf("Moves: %d\n", moves);

    getch();
    return 0;
}

/* Moves a tower from one rod to another */
void move(int disks, char from, char to, char spare)
{
    /* Without this line, the function would never stop */
    if (disks == 0)
    {
        return;
    }

    /* 1. Move the smaller disks out of the way
       2. Move the largest disk
       3. Move the smaller disks on top of it */
    move(disks - 1, from, spare, to);
    moves++;
    printf("Move disk %d from %c to %c\n", disks, from, to);
    move(disks - 1, spare, to, from);
}

/*
Output

How many disks (1 to 10)? 3
Move disk 1 from A to C
Move disk 2 from A to B
Move disk 1 from C to B
Move disk 3 from A to C
Move disk 1 from B to A
Move disk 2 from B to C
Move disk 1 from A to C
Moves: 7
*/
