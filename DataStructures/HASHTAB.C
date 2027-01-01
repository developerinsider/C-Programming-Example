/*******************************************************
 Statement - Hash table with linear probing
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define SIZE 10
#define EMPTY -1

int table[SIZE];

/* The last digit says where a number wants to go */
int hash(int key)
{
    return key % SIZE;
}

/* Returns the place of the key, or the free place where the
   search ends, or -1 if the table is full */
int find(int key, int *tries)
{
    int place = hash(key);

    for (*tries = 1; *tries <= SIZE; (*tries)++)
    {
        if (table[place] == key || table[place] == EMPTY)
            return place;
        place = (place + 1) % SIZE;    /* try the next one */
    }
    return -1;
}

int main(void)
{
    int key, place, tries, i;
    clrscr();

    for (i = 0; i < SIZE; i++)
        table[i] = EMPTY;

    printf("Numbers from 0 on, -1 ends the list: ");
    while (scanf("%d", &key) == 1 && key >= 0)
    {
        place = find(key, &tries);
        if (place == -1)
            printf("No room for %d.\n", key);
        else
            table[place] = key;
    }

    printf("\nPlace  Key   Wants to go to\n");
    for (i = 0; i < SIZE; i++)
    {
        if (table[i] == EMPTY)
            printf("%5d    -\n", i);
        else
            printf("%5d %4d   %d\n", i, table[i], hash(table[i]));
    }

    printf("\nWhich number do you look for? ");
    scanf("%d", &key);
    place = key < 0 ? -1 : find(key, &tries);
    if (place >= 0 && table[place] == key)
        printf("Found at place %d, number of tries: %d\n", place,
               tries);
    else
        printf("It is not in the table.\n");

    getch();
    return 0;
}

/*
Output

Numbers from 0 on, -1 ends the list: 23 43 13 27 88 37 -1

Place  Key   Wants to go to
    0    -
    1    -
    2    -
    3   23   3
    4   43   3
    5   13   3
    6    -
    7   27   7
    8   88   8
    9   37   7

Which number do you look for? 13
Found at place 5, number of tries: 3
*/
