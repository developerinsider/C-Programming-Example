/*******************************************************
 Statement - Deque: add and remove at both ends
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define SIZE 5

int item[SIZE], front = 0, count = 0;

void show(void)
{
    int i;
    printf("Front ->");
    for (i = 0; i < count; i++)
        printf(" %d", item[(front + i) % SIZE]);
    printf(" <- rear\n");
}

int main(void)
{
    int choice, value;
    clrscr();

    printf("1 Add front  2 Add rear  3 Take front  4 Take rear  "
           "5 Exit\n");
    do
    {
        printf("Choice: ");
        if (scanf("%d", &choice) != 1)
            choice = 5;    /* a letter also ends the program */

        if ((choice == 1 || choice == 2) && count == SIZE)
            printf("The deque is full.\n");
        else if (choice == 1 || choice == 2)
        {
            printf("Value: ");
            scanf("%d", &value);
            if (choice == 1)
            {
                /* One place back. Before 0 comes the last one */
                front = (front + SIZE - 1) % SIZE;
                item[front] = value;
            }
            else
                item[(front + count) % SIZE] = value;
            count++;
            show();
        }
        else if ((choice == 3 || choice == 4) && count == 0)
            printf("The deque is empty.\n");
        else if (choice == 3)
        {
            printf("Taken: %d\n", item[front]);
            front = (front + 1) % SIZE;
            count--;
            show();
        }
        else if (choice == 4)
        {
            count--;
            printf("Taken: %d\n", item[(front + count) % SIZE]);
            show();
        }
    } while (choice != 5);

    getch();
    return 0;
}

/*
Output

1 Add front  2 Add rear  3 Take front  4 Take rear  5 Exit
Choice: 2
Value: 20
Front -> 20 <- rear
Choice: 2
Value: 30
Front -> 20 30 <- rear
Choice: 1
Value: 10
Front -> 10 20 30 <- rear
Choice: 4
Taken: 30
Front -> 10 20 <- rear
Choice: 3
Taken: 10
Front -> 20 <- rear
Choice: 5
*/
