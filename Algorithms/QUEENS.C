/*******************************************************
 Statement - N queens with backtracking
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

#define MAX 10

int column[MAX], size, found = 0;

/* Is this place in the row safe from all queens above? */
int safe(int row, int place)
{
    int i;
    for (i = 0; i < row; i++)
        if (column[i] == place ||
            abs(column[i] - place) == row - i)
            return 0;
    return 1;
}

void show(void)
{
    int row, i;
    for (row = 0; row < size; row++)
    {
        for (i = 0; i < size; i++)
            printf(column[row] == i ? " Q" : " .");
        printf("\n");
    }
}

/* Puts a queen into this row and then into the next ones */
void search(int row)
{
    int place;

    if (row == size)
    {
        found++;
        if (found == 1)
            show();
        return;
    }
    for (place = 0; place < size; place++)
    {
        if (safe(row, place))
        {
            column[row] = place;
            search(row + 1);
        }
    }
}

int main(void)
{
    clrscr();

    printf("How many queens (1 to %d)? ", MAX);
    scanf("%d", &size);
    if (size < 1 || size > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }

    printf("\n");
    search(0);
    printf("\nSolutions: %d\n", found);

    getch();
    return 0;
}

/*
Output

How many queens (1 to 10)? 8

 Q . . . . . . .
 . . . . Q . . .
 . . . . . . . Q
 . . . . . Q . .
 . . Q . . . . .
 . . . . . . Q .
 . Q . . . . . .
 . . . Q . . . .

Solutions: 92
*/
