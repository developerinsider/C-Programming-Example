/*******************************************************
 Statement - Delete a number from a list
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 20

int main(void)
{
    int number[MAX];
    int size, i, value, kept = 0;
    clrscr();

    printf("How many numbers (1 to %d)? ", MAX);
    scanf("%d", &size);
    if (size < 1 || size > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }

    printf("Enter %d numbers: ", size);
    for (i = 0; i < size; i++)
    {
        scanf("%d", &number[i]);
    }

    printf("Which number should be deleted? ");
    scanf("%d", &value);

    /* Copy every number that stays to the next free place */
    for (i = 0; i < size; i++)
    {
        if (number[i] != value)
        {
            number[kept] = number[i];
            kept++;
        }
    }

    if (kept == size)
    {
        printf("%d is not in the list.\n", value);
    }
    else
    {
        printf("Deleted: %d\n", size - kept);
        printf("The list is now: ");
        for (i = 0; i < kept; i++)
        {
            printf("%d ", number[i]);
        }
    }

    getch();
    return 0;
}

/*
Output

Run 1
How many numbers (1 to 20)? 5
Enter 5 numbers: 23 10 55 81 55
Which number should be deleted? 55
Deleted: 2
The list is now: 23 10 81

Run 2
How many numbers (1 to 20)? 3
Enter 3 numbers: 1 2 3
Which number should be deleted? 9
9 is not in the list.
*/
