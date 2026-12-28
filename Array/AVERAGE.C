/*******************************************************
 Statement - Find the sum and the average of an array
             and count the numbers above the average
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 30

int main(void)
{
    int number[MAX];
    int n, i, above = 0;
    long sum = 0;
    double average;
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
        sum += number[i];
    }

    /* Without (double), the decimals would be lost */
    average = (double)sum / n;

    /* Now the average is known. Look at every number again. */
    for (i = 0; i < n; i++)
    {
        if (number[i] > average)
        {
            above++;
        }
    }

    printf("Sum: %ld\n", sum);
    printf("Average: %.2f\n", average);
    printf("Numbers above the average: %d\n", above);

    getch();
    return 0;
}

/*
Output

How many numbers (1 to 30)? 6
Enter 6 numbers: 45 78 62 90 55 71
Sum: 401
Average: 66.83
Numbers above the average: 3
*/
