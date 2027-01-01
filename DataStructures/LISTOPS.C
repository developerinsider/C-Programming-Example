/*******************************************************
 Statement - Linked list: insert at the start, at the end
             or at any place, and delete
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

struct node *head = NULL;

/* Place 1 is the start. A large number means the end. */
void insert(int place, int value)
{
    struct node *item = (struct node *)malloc(sizeof(struct node));
    struct node *before = head;

    if (item == NULL)
    {
        printf("Not enough memory.\n");
        return;
    }
    item->value = value;

    if (place <= 1 || head == NULL)
    {
        item->next = head;
        head = item;
        return;
    }
    while (place > 2 && before->next != NULL)
    {
        before = before->next;
        place--;
    }
    item->next = before->next;
    before->next = item;
}

/* Deletes the first node with this value */
void removeValue(int value)
{
    struct node *item = head, *before = NULL;

    while (item != NULL && item->value != value)
    {
        before = item;
        item = item->next;
    }
    if (item == NULL)
    {
        printf("%d is not in the list.\n", value);
        return;
    }
    if (before == NULL)
        head = item->next;
    else
        before->next = item->next;
    free(item);
}

void show(void)
{
    struct node *item;
    for (item = head; item != NULL; item = item->next)
        printf("%d -> ", item->value);
    printf("end\n");
}

int main(void)
{
    int choice, place, value;
    struct node *item;
    clrscr();

    do
    {
        printf("1 Start  2 End  3 Place  4 Delete  5 Exit: ");
        if (scanf("%d", &choice) != 1)
            choice = 5;    /* a letter also ends the program */
        if (choice < 1 || choice > 4)
            continue;

        place = choice == 1 ? 1 : 32767;
        if (choice == 3)
        {
            printf("Place: ");
            scanf("%d", &place);
        }
        printf("Value: ");
        scanf("%d", &value);
        if (choice == 4)
            removeValue(value);
        else
            insert(place, value);
        show();
    } while (choice != 5);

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

1 Start  2 End  3 Place  4 Delete  5 Exit: 2
Value: 10
10 -> end
1 Start  2 End  3 Place  4 Delete  5 Exit: 2
Value: 30
10 -> 30 -> end
1 Start  2 End  3 Place  4 Delete  5 Exit: 1
Value: 5
5 -> 10 -> 30 -> end
1 Start  2 End  3 Place  4 Delete  5 Exit: 3
Place: 3
Value: 20
5 -> 10 -> 20 -> 30 -> end
1 Start  2 End  3 Place  4 Delete  5 Exit: 4
Value: 5
10 -> 20 -> 30 -> end
1 Start  2 End  3 Place  4 Delete  5 Exit: 4
Value: 99
99 is not in the list.
10 -> 20 -> 30 -> end
1 Start  2 End  3 Place  4 Delete  5 Exit: 5
*/
