/*******************************************************
 Statement - Sum, mean and standard deviation with pointers
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>
#include <math.h>

#define MAX 50

int main(void)
{
    double numbers[MAX], *p, *end;
    double sum = 0, squares = 0, mean;
    int count;
    clrscr();

    printf("How many numbers (1 to %d)? ", MAX);
    scanf("%d", &count);
    if (count < 1 || count > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }

    /* end is the address just past the last number */
    end = numbers + count;

    printf("Enter the numbers: ");
    for (p = numbers; p < end; p++)
    {
        scanf("%lf", p);        /* p is an address already */
        sum = sum + *p;
    }
    mean = sum / count;

    /* How far is each number away from the mean? */
    for (p = numbers; p < end; p++)
    {
        squares = squares + (*p - mean) * (*p - mean);
    }

    printf("Sum               : %.3f\n", sum);
    printf("Mean              : %.3f\n", mean);
    printf("Standard deviation: %.3f\n", sqrt(squares / count));

    getch();
    return 0;
}

/*
Output

How many numbers (1 to 50)? 5
Enter the numbers: 2 4 4 5 10
Sum               : 25.000
Mean              : 5.000
Standard deviation: 2.683
*/
