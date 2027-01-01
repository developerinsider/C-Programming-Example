/*******************************************************
 Statement - Insert a number at any place of an array
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 20

int main(void)
{
    int a[MAX], count, place, value, i;
    clrscr();

    printf("How many numbers (1 to %d)? ", MAX - 1);
    scanf("%d", &count);
    if (count < 1 || count > MAX - 1)
    {
        printf("Please enter 1 to %d.\n", MAX - 1);
        getch();
        return 0;
    }
    printf("Numbers: ");
    for (i = 0; i < count; i++)
        scanf("%d", &a[i]);

    printf("New number: ");
    scanf("%d", &value);
    printf("Place (1 to %d): ", count + 1);
    scanf("%d", &place);
    if (place < 1 || place > count + 1)
    {
        printf("There is no such place.\n");
        getch();
        return 0;
    }

    /* Everybody behind this place moves up, the last one first */
    for (i = count; i >= place; i--)
        a[i] = a[i - 1];
    a[place - 1] = value;
    count++;

    printf("\nNow:");
    for (i = 0; i < count; i++)
        printf(" %d", a[i]);
    printf("\n");

    getch();
    return 0;
}

/*
Output

How many numbers (1 to 19)? 5
Numbers: 10 20 30 40 50
New number: 25
Place (1 to 6): 3

Now: 10 20 25 30 40 50
*/
