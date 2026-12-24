/*******************************************************
 Statement - Print the Fibonacci series
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int count, i;
    long current = 0, next = 1, sum;
    clrscr();

    printf("How many numbers (1 to 45)? ");
    scanf("%d", &count);

    if (count < 1 || count > 45)
    {
        printf("Please enter a number from 1 to 45.\n");
        getch();
        return 0;
    }

    for (i = 1; i <= count; i++)
    {
        printf("%ld ", current);

        sum = current + next;
        current = next;
        next = sum;
    }

    getch();
    return 0;
}

/*
Output

How many numbers (1 to 45)? 10
0 1 1 2 3 5 8 13 21 34
*/
