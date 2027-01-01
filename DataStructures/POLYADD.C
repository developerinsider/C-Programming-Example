/*******************************************************
 Statement - Add two polynomials with linked lists
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

struct term
{
    int number, power;
    struct term *next;
};

/* Puts the term into its place, the highest power first.
   If the power is there already, the numbers are added. */
struct term *add(struct term *head, int number, int power)
{
    struct term *item, *before = NULL, *here = head;

    while (here != NULL && here->power > power)
    {
        before = here;
        here = here->next;
    }
    if (here != NULL && here->power == power)
    {
        here->number = here->number + number;
        return head;
    }

    item = (struct term *)malloc(sizeof(struct term));
    if (item == NULL)
    {
        printf("Not enough memory.\n");
        return head;
    }
    item->number = number;
    item->power = power;
    item->next = here;
    if (before == NULL)
        return item;
    before->next = item;
    return head;
}

struct term *readTerms(void)
{
    struct term *head = NULL;
    int count, number, power;

    printf("How many terms? ");
    scanf("%d", &count);
    printf("Number and power of each term: ");
    while (count-- > 0)
    {
        scanf("%d %d", &number, &power);
        head = add(head, number, power);
    }
    return head;
}

void show(struct term *item)
{
    int printed = 0;

    for (; item != NULL; item = item->next)
    {
        if (item->number == 0)
            continue;
        if (printed)
            printf(item->number < 0 ? " - " : " + ");
        else if (item->number < 0)
            printf("-");
        if (abs(item->number) != 1 || item->power == 0)
            printf("%d", abs(item->number));
        if (item->power > 0)
            printf("x");
        if (item->power > 1)
            printf("^%d", item->power);
        printed = 1;
    }
    printf(printed ? "\n" : "0\n");
}

void freeList(struct term *head)
{
    struct term *item;
    while (head != NULL)
    {
        item = head;
        head = head->next;
        free(item);
    }
}

int main(void)
{
    struct term *a, *b, *sum = NULL, *item;
    clrscr();

    a = readTerms();
    b = readTerms();
    for (item = a; item != NULL; item = item->next)
        sum = add(sum, item->number, item->power);
    for (item = b; item != NULL; item = item->next)
        sum = add(sum, item->number, item->power);

    printf("\nFirst:  ");
    show(a);
    printf("Second: ");
    show(b);
    printf("Sum:    ");
    show(sum);

    freeList(a);
    freeList(b);
    freeList(sum);
    getch();
    return 0;
}

/*
Output

How many terms? 3
Number and power of each term: 5 2 4 1 2 0
How many terms? 3
Number and power of each term: 3 3 -7 1 6 0

First:  5x^2 + 4x + 2
Second: 3x^3 - 7x + 6
Sum:    3x^3 + 5x^2 - 3x + 8
*/
