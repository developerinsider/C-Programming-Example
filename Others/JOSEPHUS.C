/*******************************************************
 Statement - Josephus problem: who is the last one in the circle?
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 50

int main(void)
{
    int person[MAX], n, step, i, place = 0, left;
    clrscr();

    printf("How many people (1 to %d)? ", MAX);
    scanf("%d", &n);
    printf("Every which one has to go? ");
    scanf("%d", &step);
    if (n < 1 || n > MAX || step < 1)
    {
        printf("This does not work.\n");
        getch();
        return 0;
    }
    for (i = 0; i < n; i++)
        person[i] = i + 1;

    printf("\nThey leave:");
    for (left = n; left > 1; left--)
    {
        /* Count on, and start again after the last one */
        place = (place + step - 1) % left;
        printf(" %d", person[place]);
        for (i = place; i < left - 1; i++)
            person[i] = person[i + 1];    /* close the gap */
    }
    printf("\nThe last one: %d\n", person[0]);

    /* The same without an array */
    place = 0;
    for (i = 2; i <= n; i++)
        place = (place + step) % i;
    printf("Calculated:   %d\n", place + 1);

    getch();
    return 0;
}

/*
Output

How many people (1 to 50)? 7
Every which one has to go? 3

They leave: 3 6 2 7 5 1
The last one: 4
Calculated:   4
*/
