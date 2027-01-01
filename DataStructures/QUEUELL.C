/*******************************************************
 Statement - Queue with a linked list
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

struct node *front = NULL, *rear = NULL;

/* New values stand at the rear */
void enqueue(int value)
{
    struct node *item = (struct node *)malloc(sizeof(struct node));

    if (item == NULL)
    {
        printf("Not enough memory.\n");
        return;
    }
    item->value = value;
    item->next = NULL;
    if (rear == NULL)
        front = item;
    else
        rear->next = item;
    rear = item;
}

/* The first one leaves at the front */
void dequeue(void)
{
    struct node *item = front;

    if (item == NULL)
    {
        printf("The queue is empty.\n");
        return;
    }
    printf("Taken: %d\n", item->value);
    front = item->next;
    if (front == NULL)
        rear = NULL;    /* that was the last one */
    free(item);
}

void show(void)
{
    struct node *item;

    printf("Front");
    for (item = front; item != NULL; item = item->next)
        printf(" -> %d", item->value);
    printf(" -> end\n");
}

int main(void)
{
    int choice, value;
    clrscr();

    do
    {
        printf("1 Add  2 Remove  3 Show  4 Exit: ");
        if (scanf("%d", &choice) != 1)
            choice = 4;    /* a letter also ends the program */

        if (choice == 1)
        {
            printf("Value: ");
            scanf("%d", &value);
            enqueue(value);
        }
        else if (choice == 2)
            dequeue();
        else if (choice == 3)
            show();
    } while (choice != 4);

    while (front != NULL)
        dequeue();

    getch();
    return 0;
}

/*
Output

1 Add  2 Remove  3 Show  4 Exit: 1
Value: 10
1 Add  2 Remove  3 Show  4 Exit: 1
Value: 20
1 Add  2 Remove  3 Show  4 Exit: 1
Value: 30
1 Add  2 Remove  3 Show  4 Exit: 3
Front -> 10 -> 20 -> 30 -> end
1 Add  2 Remove  3 Show  4 Exit: 2
Taken: 10
1 Add  2 Remove  3 Show  4 Exit: 3
Front -> 20 -> 30 -> end
1 Add  2 Remove  3 Show  4 Exit: 2
Taken: 20
1 Add  2 Remove  3 Show  4 Exit: 2
Taken: 30
1 Add  2 Remove  3 Show  4 Exit: 2
The queue is empty.
1 Add  2 Remove  3 Show  4 Exit: 4
*/
