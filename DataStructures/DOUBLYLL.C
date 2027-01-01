/*******************************************************
 Statement - Doubly linked list:
             go through it in both directions
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

struct node
{
    int value;
    struct node *before, *after;
};

struct node *first = NULL, *last = NULL;

void append(int value)
{
    struct node *item = (struct node *)malloc(sizeof(struct node));

    if (item == NULL)
    {
        printf("Not enough memory.\n");
        return;
    }
    item->value = value;
    item->before = last;
    item->after = NULL;
    if (last == NULL)
        first = item;
    else
        last->after = item;
    last = item;
}

/* Both neighbors get to know each other */
void removeNode(struct node *item)
{
    if (item->before == NULL)
        first = item->after;
    else
        item->before->after = item->after;

    if (item->after == NULL)
        last = item->before;
    else
        item->after->before = item->before;
    free(item);
}

void show(void)
{
    struct node *item;

    printf("Forward: ");
    for (item = first; item != NULL; item = item->after)
        printf(" %d", item->value);
    printf("\nBackward:");
    for (item = last; item != NULL; item = item->before)
        printf(" %d", item->value);
    printf("\n");
}

int main(void)
{
    struct node *item;
    int value;
    clrscr();

    printf("Enter numbers, 0 ends the list: ");
    while (scanf("%d", &value) == 1 && value != 0)
        append(value);
    show();

    printf("\nWhich number should be removed? ");
    scanf("%d", &value);
    for (item = first; item != NULL; item = item->after)
        if (item->value == value)
            break;
    if (item == NULL)
        printf("%d is not in the list.\n", value);
    else
        removeNode(item);
    show();

    while (first != NULL)
        removeNode(first);

    getch();
    return 0;
}

/*
Output

Enter numbers, 0 ends the list: 10 20 30 40 0
Forward:  10 20 30 40
Backward: 40 30 20 10

Which number should be removed? 30
Forward:  10 20 40
Backward: 40 20 10
*/
