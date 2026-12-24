/*******************************************************
 Statement - Rotate an array by one place to the left
             (cyclic permutation)
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 30

int main(void)
{
    int number[MAX];
    int n, i, first;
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

    /* Remember the first element, move all others one place
       to the left, and put the first one at the end */
    first = number[0];
    for (i = 0; i < n - 1; i++)
    {
        number[i] = number[i + 1];
    }
    number[n - 1] = first;

    printf("After the rotation: ");
    for (i = 0; i < n; i++)
    {
        printf("%d ", number[i]);
    }

    getch();
    return 0;
}

/*
Output

How many numbers (1 to 30)? 5
Enter 5 numbers: 10 30 20 45 18
After the rotation: 30 20 45 18 10
*/
