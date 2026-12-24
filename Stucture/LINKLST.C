/*******************************************************
 Statement - Create a linked list, remove a value
             and print the list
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

struct node *append(struct node *head, int value);
struct node *removeValue(struct node *head, int value);
void printList(struct node *head);
void freeList(struct node *head);

int main(void)
{
    struct node *head = NULL;
    int value;
    clrscr();

    printf("Enter numbers, 0 ends the list: ");
    while (scanf("%d", &value) == 1 && value != 0)
    {
        head = append(head, value);
    }
    printList(head);

    printf("Which number should be removed? ");
    scanf("%d", &value);
    head = removeValue(head, value);
    printList(head);

    freeList(head);
    getch();
    return 0;
}

/* Adds a node at the end and returns the first node */
struct node *append(struct node *head, int value)
{
    struct node *last;
    struct node *item = (struct node *)malloc(sizeof(struct node));

    if (item == NULL)
    {
        printf("Not enough memory.\n");
        return head;
    }
    item->value = value;
    item->next = NULL;

    if (head == NULL)
        return item;

    last = head;
    while (last->next != NULL)
        last = last->next;
    last->next = item;

    return head;
}

/* Removes the first node with this value */
struct node *removeValue(struct node *head, int value)
{
    struct node *item = head;
    struct node *before = NULL;

    while (item != NULL && item->value != value)
    {
        before = item;
        item = item->next;
    }

    if (item == NULL)
    {
        printf("%d is not in the list.\n", value);
        return head;
    }

    /* Let the chain skip this node, then give its memory back */
    if (before == NULL)
        head = item->next;
    else
        before->next = item->next;
    free(item);

    return head;
}

void printList(struct node *head)
{
    while (head != NULL)
    {
        printf("%d -> ", head->value);
        head = head->next;
    }
    printf("NULL\n");
}

void freeList(struct node *head)
{
    struct node *next;

    while (head != NULL)
    {
        next = head->next;
        free(head);
        head = next;
    }
}

/*
Output

Enter numbers, 0 ends the list: 10 20 30 40 0
10 -> 20 -> 30 -> 40 -> NULL
Which number should be removed? 30
10 -> 20 -> 40 -> NULL
*/
