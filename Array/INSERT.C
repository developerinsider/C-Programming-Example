/*******************************************************
 Statement - Sort an array with insertion sort
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 15

int main(void)
{
    int number[MAX];
    int n, i, pass, value;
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

    for (pass = 1; pass < n; pass++)
    {
        /* Take the next number out of the row */
        value = number[pass];

        /* Move every larger number one place to the right */
        i = pass - 1;
        while (i >= 0 && number[i] > value)
        {
            number[i + 1] = number[i];
            i--;
        }

        /* Put the number into the gap */
        number[i + 1] = value;

        /* The numbers on the left of the line are sorted */
        printf("Insert %d: ", value);
        for (i = 0; i < n; i++)
        {
            if (i == pass + 1)
            {
                printf("| ");
            }
            printf("%d ", number[i]);
        }
        printf("\n");
    }

    printf("Sorted: ");
    for (i = 0; i < n; i++)
    {
        printf("%d ", number[i]);
    }

    getch();
    return 0;
}

/*
Output

How many numbers (1 to 15)? 8
Enter 8 numbers: 45 12 78 3 56 23 9 34
Insert 12: 12 45 | 78 3 56 23 9 34
Insert 78: 12 45 78 | 3 56 23 9 34
Insert 3: 3 12 45 78 | 56 23 9 34
Insert 56: 3 12 45 56 78 | 23 9 34
Insert 23: 3 12 23 45 56 78 | 9 34
Insert 9: 3 9 12 23 45 56 78 | 34
Insert 34: 3 9 12 23 34 45 56 78
Sorted: 3 9 12 23 34 45 56 78
*/
