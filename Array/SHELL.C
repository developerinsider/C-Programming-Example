/*******************************************************
 Statement - Shell sort: first far apart, then close together
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 15

int main(void)
{
    int a[MAX], n, i, j, x, gap;
    clrscr();

    printf("How many numbers (1 to %d)? ", MAX);
    scanf("%d", &n);
    if (n < 1 || n > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }
    printf("Numbers: ");
    for (i = 0; i < n; i++)
        scanf("%d", &a[i]);

    printf("\n");
    for (gap = n / 2; gap > 0; gap = gap / 2)
    {
        /* An insertion sort with steps of this size */
        for (i = gap; i < n; i++)
        {
            x = a[i];
            for (j = i; j >= gap && a[j - gap] > x; j = j - gap)
                a[j] = a[j - gap];
            a[j] = x;
        }
        printf("Gap %d:", gap);
        for (i = 0; i < n; i++)
            printf(" %d", a[i]);
        printf("\n");
    }

    getch();
    return 0;
}

/*
Output

How many numbers (1 to 15)? 8
Numbers: 23 12 1 8 34 54 2 3

Gap 4: 23 12 1 3 34 54 2 8
Gap 2: 1 3 2 8 23 12 34 54
Gap 1: 1 2 3 8 12 23 34 54
*/
