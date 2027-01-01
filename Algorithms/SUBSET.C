/*******************************************************
 Statement - Sum of subsets with backtracking
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 15

int number[MAX], chosen[MAX], count, target, found = 0;

/* Decides about number i. sum is what we have so far,
   rest is the sum of all numbers that are left */
void search(int i, int sum, int rest)
{
    int j;

    if (sum == target)
    {
        found++;
        printf("%d:", found);
        for (j = 0; j < i; j++)
            if (chosen[j])
                printf(" %d", number[j]);
        printf("\n");
        return;
    }
    if (i == count || sum > target || sum + rest < target)
        return;    /* this cannot work any more */

    chosen[i] = 1;
    search(i + 1, sum + number[i], rest - number[i]);
    chosen[i] = 0;
    search(i + 1, sum, rest - number[i]);
}

int main(void)
{
    int i, all = 0;
    clrscr();

    printf("How many numbers (1 to %d)? ", MAX);
    scanf("%d", &count);
    if (count < 1 || count > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }
    printf("Positive numbers: ");
    for (i = 0; i < count; i++)
    {
        scanf("%d", &number[i]);
        all = all + number[i];
    }
    printf("Sum we look for: ");
    scanf("%d", &target);

    printf("\n");
    search(0, 0, all);
    printf("Solutions: %d\n", found);

    getch();
    return 0;
}

/*
Output

How many numbers (1 to 15)? 6
Positive numbers: 5 10 12 13 15 18
Sum we look for: 30

1: 5 10 15
2: 5 12 13
3: 12 18
Solutions: 3
*/
