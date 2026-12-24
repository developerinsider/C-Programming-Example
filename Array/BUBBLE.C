/*******************************************************
 Statement - Sort an array with bubble sort
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 30

int main(void)
{
    int number[MAX];
    int n, i, pass, temp, swapped;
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
        swapped = 0;

        /* Swap neighbors that are in the wrong order. After each
           pass, the largest remaining number is in its place. */
        for (i = 0; i < n - pass; i++)
        {
            if (number[i] > number[i + 1])
            {
                temp = number[i];
                number[i] = number[i + 1];
                number[i + 1] = temp;
                swapped = 1;
            }
        }

        /* No swap means that the array is sorted already */
        if (!swapped)
        {
            break;
        }

        printf("Pass %d: ", pass);
        for (i = 0; i < n; i++)
        {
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

How many numbers (1 to 30)? 6
Enter 6 numbers: 64 34 25 12 22 11
Pass 1: 34 25 12 22 11 64
Pass 2: 25 12 22 11 34 64
Pass 3: 12 22 11 25 34 64
Pass 4: 12 11 22 25 34 64
Pass 5: 11 12 22 25 34 64
Sorted: 11 12 22 25 34 64
*/
