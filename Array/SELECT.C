/*******************************************************
 Statement - Sort an array with selection sort
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 15

int main(void)
{
    int number[MAX];
    int n, i, pass, smallest, temp;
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

    for (pass = 0; pass < n - 1; pass++)
    {
        /* Find the smallest number that is not sorted yet */
        smallest = pass;
        for (i = pass + 1; i < n; i++)
        {
            if (number[i] < number[smallest])
            {
                smallest = i;
            }
        }

        /* Swap it with the first number of this part */
        temp = number[pass];
        number[pass] = number[smallest];
        number[smallest] = temp;

        /* The numbers on the left of the line are sorted */
        printf("Pass %d: ", pass + 1);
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
Pass 1: 3 | 12 78 45 56 23 9 34
Pass 2: 3 9 | 78 45 56 23 12 34
Pass 3: 3 9 12 | 45 56 23 78 34
Pass 4: 3 9 12 23 | 56 45 78 34
Pass 5: 3 9 12 23 34 | 45 78 56
Pass 6: 3 9 12 23 34 45 | 78 56
Pass 7: 3 9 12 23 34 45 56 | 78
Sorted: 3 9 12 23 34 45 56 78
*/
