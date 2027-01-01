/*******************************************************
 Statement - Stack with a linked list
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

struct node *top = NULL;

/* The new node lies on top of the old one */
void push(int value)
{
    struct node *item = (struct node *)malloc(sizeof(struct node));

    if (item == NULL)
    {
        printf("Not enough memory.\n");
        return;
    }
    item->value = value;
    item->next = top;
    top = item;
}

void pop(void)
{
    struct node *item = top;

    if (item == NULL)
    {
        printf("The stack is empty.\n");
        return;
    }
    printf("Taken: %d\n", item->value);
    top = item->next;
    free(item);
}

void show(void)
{
    struct node *item;

    printf("Top");
    for (item = top; item != NULL; item = item->next)
        printf(" -> %d", item->value);
    printf(" -> end\n");
}

int main(void)
{
    int choice, value;
    clrscr();

    do
    {
        printf("1 Push  2 Pop  3 Show  4 Exit: ");
        if (scanf("%d", &choice) != 1)
            choice = 4;    /* a letter also ends the program */

        if (choice == 1)
        {
            printf("Value: ");
            scanf("%d", &value);
            push(value);
        }
        else if (choice == 2)
            pop();
        else if (choice == 3)
            show();
    } while (choice != 4);

    while (top != NULL)
        pop();

    getch();
    return 0;
}

/*
Output

1 Push  2 Pop  3 Show  4 Exit: 1
Value: 10
1 Push  2 Pop  3 Show  4 Exit: 1
Value: 20
1 Push  2 Pop  3 Show  4 Exit: 1
Value: 30
1 Push  2 Pop  3 Show  4 Exit: 3
Top -> 30 -> 20 -> 10 -> end
1 Push  2 Pop  3 Show  4 Exit: 2
Taken: 30
1 Push  2 Pop  3 Show  4 Exit: 3
Top -> 20 -> 10 -> end
1 Push  2 Pop  3 Show  4 Exit: 2
Taken: 20
1 Push  2 Pop  3 Show  4 Exit: 2
Taken: 10
1 Push  2 Pop  3 Show  4 Exit: 2
The stack is empty.
1 Push  2 Pop  3 Show  4 Exit: 4
*/
