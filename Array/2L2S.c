/*******************************************************
 Statement - Find the second largest and the second smallest
             number in a list, and look for their average
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 30

int main(void)
{
    int number[MAX];
    int n, i, j, temp;
    int large, small, found = 0;
    long sum;
    clrscr();

    printf("How many numbers (2 to %d)? ", MAX);
    scanf("%d", &n);
    if (n < 2 || n > MAX)
    {
        printf("Please enter 2 to %d.\n", MAX);
        getch();
        return 0;
    }

    printf("Enter %d numbers: ", n);
    for (i = 0; i < n; i++)
        scanf("%d", &number[i]);

    /* Sort from large to small */
    for (i = 0; i < n - 1; i++)
    {
        for (j = i + 1; j < n; j++)
        {
            if (number[i] < number[j])
            {
                temp = number[i];
                number[i] = number[j];
                number[j] = temp;
            }
        }
    }

    printf("Sorted: ");
    for (i = 0; i < n; i++)
        printf("%d ", number[i]);
    printf("\n");

    /* Skip equal numbers: in 9 9 5 the second largest is 5 */
    large = 0;
    while (large < n && number[large] == number[0])
        large++;
    small = n - 1;
    while (small >= 0 && number[small] == number[n - 1])
        small--;

    if (large == n)
    {
        printf("All numbers are equal.\n");
        getch();
        return 0;
    }

    printf("Second largest : %d\n", number[large]);
    printf("Second smallest: %d\n", number[small]);

    /* Compare with twice the number, so that nothing is rounded */
    sum = (long)number[large] + number[small];
    for (i = 0; i < n; i++)
    {
        if (2L * number[i] == sum)
            found = 1;
    }

    printf("Their average %.1f is ", sum / 2.0);
    if (found)
        printf("in the list.\n");
    else
        printf("not in the list.\n");

    getch();
    return 0;
}

/*
Output

How many numbers (2 to 30)? 6
Enter 6 numbers: 30 80 10 40 70 90
Sorted: 90 80 70 40 30 10
Second largest : 80
Second smallest: 30
Their average 55.0 is not in the list.
*/
