/*******************************************************
 Statement - Counting sort: count, but never compare
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 30
#define LARGEST 20

int main(void)
{
    int a[MAX], count[LARGEST + 1], n, i, k, place = 0;
    clrscr();

    printf("How many numbers (1 to %d)? ", MAX);
    scanf("%d", &n);
    if (n < 1 || n > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }
    for (i = 0; i <= LARGEST; i++)
        count[i] = 0;
    printf("Numbers from 0 to %d: ", LARGEST);
    for (i = 0; i < n; i++)
    {
        scanf("%d", &a[i]);
        if (a[i] < 0 || a[i] > LARGEST)
        {
            printf("Only numbers from 0 to %d.\n", LARGEST);
            getch();
            return 0;
        }
        count[a[i]]++;
    }

    printf("\nNumber  How often\n");
    for (i = 0; i <= LARGEST; i++)
    {
        if (count[i] > 0)
            printf("%6d %10d\n", i, count[i]);
        for (k = 0; k < count[i]; k++)
            a[place++] = i;
    }

    printf("\nSorted:");
    for (i = 0; i < n; i++)
        printf(" %d", a[i]);
    printf("\n");

    getch();
    return 0;
}

/*
Output

How many numbers (1 to 30)? 8
Numbers from 0 to 20: 4 2 2 8 3 3 1 2

Number  How often
     1          1
     2          3
     3          2
     4          1
     8          1

Sorted: 1 2 2 2 3 3 4 8
*/
