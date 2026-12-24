/*******************************************************
 Statement - Find the smallest element of an array
             and its position
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 100

int main(void)
{
    int number[MAX];
    int n, i, position = 0;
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

    /* Remember where the smallest number so far is */
    for (i = 1; i < n; i++)
    {
        if (number[i] < number[position])
        {
            position = i;
        }
    }

    printf("The smallest number is %d.\n", number[position]);
    printf("It is number %d in the list, ", position + 1);
    printf("at index %d.\n", position);

    getch();
    return 0;
}

/*
Output

How many numbers (1 to 100)? 5
Enter 5 numbers: 7 3 9 2 8
The smallest number is 2.
It is number 4 in the list, at index 3.
*/
