/*******************************************************
 Statement - Find a number in an array
             with linear search
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 30

int linearSearch(int number[], int n, int value);

int main(void)
{
    int number[MAX];
    int n, i, value, place;
    clrscr();

    printf("How many numbers (1 to %d)? ", MAX);
    scanf("%d", &n);
    if (n < 1 || n > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }

    printf("Enter %d numbers: ", n);
    for (i = 0; i < n; i++)
    {
        scanf("%d", &number[i]);
    }

    printf("Which number do you look for? ");
    scanf("%d", &value);

    place = linearSearch(number, n, value);
    if (place >= 0)
    {
        printf("Found %d at index %d.\n", value, place);
        printf("It is number %d in the list.\n", place + 1);
    }
    else
    {
        printf("%d is not in the array.\n", value);
    }

    getch();
    return 0;
}

/* Returns the index of the first match, or -1 */
int linearSearch(int number[], int n, int value)
{
    int i;

    for (i = 0; i < n; i++)
    {
        if (number[i] == value)
        {
            return i;
        }
    }

    return -1;
}

/*
Output

Run 1
How many numbers (1 to 30)? 6
Enter 6 numbers: 27 4 63 15 8 31
Which number do you look for? 15
Found 15 at index 3.
It is number 4 in the list.

Run 2
How many numbers (1 to 30)? 6
Enter 6 numbers: 27 4 63 15 8 31
Which number do you look for? 20
20 is not in the array.
*/
