/*******************************************************
 Statement - Find a number in a sorted array
             with binary search
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define SIZE 10

int main(void)
{
    /* Binary search works only if the numbers are sorted */
    int number[SIZE] = {3, 8, 12, 17, 21, 34, 45, 58, 72, 90};
    int low = 0, high = SIZE - 1, middle;
    int i, value, steps = 0, position = -1;
    clrscr();

    printf("The numbers: ");
    for (i = 0; i < SIZE; i++)
        printf("%d ", number[i]);

    printf("\nWhich number do you look for? ");
    scanf("%d", &value);

    while (low <= high)
    {
        middle = low + (high - low) / 2;
        steps++;
        printf("Step %d: compare with %d\n", steps, number[middle]);

        if (number[middle] == value)
        {
            position = middle;
            break;
        }

        if (number[middle] < value)
            low = middle + 1;
        else
            high = middle - 1;
    }

    if (position >= 0)
        printf("Found %d at index %d.\n", value, position);
    else
        printf("%d is not in the array.\n", value);

    getch();
    return 0;
}

/*
Output

Run 1
The numbers: 3 8 12 17 21 34 45 58 72 90
Which number do you look for? 45
Step 1: compare with 21
Step 2: compare with 58
Step 3: compare with 34
Step 4: compare with 45
Found 45 at index 6.

Run 2
The numbers: 3 8 12 17 21 34 45 58 72 90
Which number do you look for? 20
Step 1: compare with 21
Step 2: compare with 8
Step 3: compare with 12
Step 4: compare with 17
20 is not in the array.
*/
