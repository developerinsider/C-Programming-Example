/*******************************************************
 Statement - Reverse a linked list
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

/* Turns every arrow around and returns the new start */
struct node *reverse(struct node *head)
{
    struct node *before = NULL, *item = head, *after;

    while (item != NULL)
    {
        after = item->next;     /* remember the rest */
        item->next = before;    /* turn the arrow around */
        before = item;
        item = after;
    }
    return before;
}

void show(struct node *item)
{
    for (; item != NULL; item = item->next)
        printf("%d -> ", item->value);
    printf("end\n");
}

int main(void)
{
    struct node *head = NULL, *last = NULL, *item;
    int value;
    clrscr();

    printf("Enter numbers, 0 ends the list: ");
    while (scanf("%d", &value) == 1 && value != 0)
    {
        item = (struct node *)malloc(sizeof(struct node));
        if (item == NULL)
            break;
        item->value = value;
        item->next = NULL;
        if (last == NULL)
            head = item;
        else
            last->next = item;
        last = item;
    }

    printf("\nBefore: ");
    show(head);
    head = reverse(head);
    printf("After:  ");
    show(head);

    while (head != NULL)
    {
        item = head;
        head = head->next;
        free(item);
    }

    getch();
    return 0;
}

/*
Output

Enter numbers, 0 ends the list: 10 20 30 40 0

Before: 10 -> 20 -> 30 -> 40 -> end
After:  40 -> 30 -> 20 -> 10 -> end
*/
