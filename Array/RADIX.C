/*******************************************************
 Statement - Radix sort: sort by the last digit, then the next
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 15

int main(void)
{
    int a[MAX], sorted[MAX], count[10];
    int n, i, largest = 0, place;
    clrscr();

    printf("How many numbers (1 to %d)? ", MAX);
    scanf("%d", &n);
    if (n < 1 || n > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }
    printf("Numbers from 0 to 9999: ");
    for (i = 0; i < n; i++)
    {
        scanf("%d", &a[i]);
        if (a[i] < 0 || a[i] > 9999)
        {
            printf("Only numbers from 0 to 9999.\n");
            getch();
            return 0;
        }
        if (a[i] > largest)
            largest = a[i];
    }

    printf("\n");
    for (place = 1; place <= 1000 && largest / place > 0;
         place = place * 10)
    {
        for (i = 0; i < 10; i++)
            count[i] = 0;
        for (i = 0; i < n; i++)
            count[a[i] / place % 10]++;
        for (i = 1; i < 10; i++)
            count[i] = count[i] + count[i - 1];

        /* From the end, so that equal digits keep their order */
        for (i = n - 1; i >= 0; i--)
            sorted[--count[a[i] / place % 10]] = a[i];

        printf("By digit %4d:", place);
        for (i = 0; i < n; i++)
        {
            a[i] = sorted[i];
            printf(" %d", a[i]);
        }
        printf("\n");
    }

    getch();
    return 0;
}

/*
Output

How many numbers (1 to 15)? 7
Numbers from 0 to 9999: 170 45 75 90 802 24 2

By digit    1: 170 90 802 2 24 45 75
By digit   10: 802 2 24 45 170 75 90
By digit  100: 2 24 45 75 90 170 802
*/
