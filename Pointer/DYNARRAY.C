/*******************************************************
 Statement - Create an array with malloc and find
             the largest number in it
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

int main(void)
{
    int *number;
    int count, i, largest;
    clrscr();

    printf("How many numbers? ");
    scanf("%d", &count);
    if (count < 1)
    {
        printf("Please enter 1 or more.\n");
        getch();
        return 0;
    }

    /* Ask for memory while the program runs */
    number = (int *)malloc(count * sizeof(int));
    if (number == NULL)
    {
        printf("Not enough memory for %d numbers.\n", count);
        getch();
        return 0;
    }

    printf("Enter %d numbers: ", count);
    for (i = 0; i < count; i++)
    {
        scanf("%d", &number[i]);
    }

    largest = number[0];
    for (i = 1; i < count; i++)
    {
        if (number[i] > largest)
        {
            largest = number[i];
        }
    }
    printf("Largest number: %d\n", largest);

    /* Give the memory back */
    free(number);

    getch();
    return 0;
}

/*
Output

Run 1
How many numbers? 5
Enter 5 numbers: 12 45 7 30 21
Largest number: 45

Run 2
How many numbers? 32000
Not enough memory for 32000 numbers.
*/
