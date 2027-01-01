/*******************************************************
 Statement - Circular queue with a linked list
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

/* One pointer is enough: rear->next is the front */
struct node *rear = NULL;

void enqueue(int value)
{
    struct node *item = (struct node *)malloc(sizeof(struct node));

    if (item == NULL)
    {
        printf("Not enough memory.\n");
        return;
    }
    item->value = value;
    if (rear == NULL)
        item->next = item;          /* a circle of one */
    else
    {
        item->next = rear->next;    /* the front comes next */
        rear->next = item;
    }
    rear = item;
}

void dequeue(void)
{
    struct node *front;

    if (rear == NULL)
    {
        printf("The queue is empty.\n");
        return;
    }
    front = rear->next;
    printf("Taken: %d\n", front->value);
    if (front == rear)
        rear = NULL;    /* that was the last one */
    else
        rear->next = front->next;
    free(front);
}

void show(void)
{
    struct node *item;

    if (rear == NULL)
    {
        printf("The queue is empty.\n");
        return;
    }
    item = rear->next;
    do
    {
        printf("%d -> ", item->value);
        item = item->next;
    } while (item != rear->next);
    printf("back to %d\n", item->value);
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

    while (rear != NULL)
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
10 -> 20 -> 30 -> back to 10
1 Add  2 Remove  3 Show  4 Exit: 2
Taken: 10
1 Add  2 Remove  3 Show  4 Exit: 3
20 -> 30 -> back to 20
1 Add  2 Remove  3 Show  4 Exit: 2
Taken: 20
1 Add  2 Remove  3 Show  4 Exit: 2
Taken: 30
1 Add  2 Remove  3 Show  4 Exit: 2
The queue is empty.
1 Add  2 Remove  3 Show  4 Exit: 4
*/
