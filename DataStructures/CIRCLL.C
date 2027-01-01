/*******************************************************
 Statement - Circular linked list:
             after the last node comes the first one again
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

struct node
{
    int value;
    struct node *next;
};

struct node *last = NULL;    /* last->next is the first node */

void append(int value)
{
    struct node *item = (struct node *)malloc(sizeof(struct node));

    if (item == NULL)
    {
        printf("Not enough memory.\n");
        return;
    }
    item->value = value;
    if (last == NULL)
        item->next = item;
    else
    {
        item->next = last->next;
        last->next = item;
    }
    last = item;
}

/* Returns 1 if the value was there */
int removeValue(int value)
{
    struct node *before = last, *item;

    if (last == NULL)
        return 0;
    do
    {
        item = before->next;
        if (item->value == value)
        {
            before->next = item->next;
            if (item == last)
                last = item == before ? NULL : before;
            free(item);
            return 1;
        }
        before = item;
    } while (before != last);
    return 0;
}

void show(void)
{
    struct node *item = last;

    if (last == NULL)
    {
        printf("The list is empty.\n");
        return;
    }
    do
    {
        item = item->next;
        printf("%d -> ", item->value);
    } while (item != last);
    printf("back to %d\n", last->next->value);
}

int main(void)
{
    struct node *item;
    int value, steps, i;
    clrscr();

    printf("Enter numbers, 0 ends the list: ");
    while (scanf("%d", &value) == 1 && value != 0)
        append(value);
    show();

    if (last != NULL)
    {
        printf("\nHow many steps shall we go? ");
        scanf("%d", &steps);
        item = last;
        for (i = 0; i < steps; i++)
        {
            item = item->next;
            printf("%d ", item->value);
        }

        printf("\n\nWhich number should be removed? ");
        scanf("%d", &value);
        if (!removeValue(value))
            printf("%d is not in the list.\n", value);
        show();
    }

    while (last != NULL)
        removeValue(last->value);

    getch();
    return 0;
}

/*
Output

Enter numbers, 0 ends the list: 10 20 30 0
10 -> 20 -> 30 -> back to 10

How many steps shall we go? 7
10 20 30 10 20 30 10

Which number should be removed? 20
10 -> 30 -> back to 10
*/
