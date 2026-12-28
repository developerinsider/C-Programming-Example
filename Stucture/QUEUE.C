/*******************************************************
 Statement - Circular queue in an array
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

/* A small queue, so that you soon see a full one */
#define SIZE 3

struct queue
{
    int item[SIZE];
    int front;      /* index of the first value */
    int rear;       /* index of the last value */
    int count;      /* number of values */
};

int isEmpty(struct queue *q);
int isFull(struct queue *q);
void enqueue(struct queue *q, int value);
int dequeue(struct queue *q);
void show(struct queue *q);

int main(void)
{
    struct queue numbers;
    int choice, value;
    clrscr();

    /* rear starts before index 0, so the first value goes there */
    numbers.front = 0;
    numbers.rear = -1;
    numbers.count = 0;
    do
    {
        printf("1 Add  2 Remove  3 Show  4 Exit: ");
        if (scanf("%d", &choice) != 1)
        {
            /* A letter also ends the program */
            choice = 4;
        }

        switch (choice)
        {
            case 1:
                if (isFull(&numbers))
                {
                    printf("Overflow: the queue is full.\n");
                }
                else
                {
                    printf("Value: ");
                    scanf("%d", &value);
                    enqueue(&numbers, value);
                }
                break;
            case 2:
                if (isEmpty(&numbers))
                {
                    printf("Underflow: the queue is empty.\n");
                }
                else
                {
                    printf("Removed: %d\n", dequeue(&numbers));
                }
                break;
            case 3:
                show(&numbers);
                break;
            case 4:
                break;
            default:
                printf("Please choose 1 to 4.\n");
        }
    } while (choice != 4);

    getch();
    return 0;
}

int isEmpty(struct queue *q)
{
    return q->count == 0;
}

int isFull(struct queue *q)
{
    return q->count == SIZE;
}

/* Adds a value at the rear. After the last index comes 0. */
void enqueue(struct queue *q, int value)
{
    q->rear = (q->rear + 1) % SIZE;
    q->item[q->rear] = value;
    q->count++;
}

/* Takes the value at the front away and returns it */
int dequeue(struct queue *q)
{
    int value = q->item[q->front];

    q->front = (q->front + 1) % SIZE;
    q->count--;
    return value;
}

/* Prints the values, each one after its index */
void show(struct queue *q)
{
    int i, place;

    if (isEmpty(q))
    {
        printf("The queue is empty.\n");
        return;
    }

    printf("From front to rear: ");
    for (i = 0; i < q->count; i++)
    {
        place = (q->front + i) % SIZE;
        printf("[%d] %d  ", place, q->item[place]);
    }
    printf("\n");
}

/*
Output

1 Add  2 Remove  3 Show  4 Exit: 1
Value: 10
1 Add  2 Remove  3 Show  4 Exit: 1
Value: 20
1 Add  2 Remove  3 Show  4 Exit: 1
Value: 30
1 Add  2 Remove  3 Show  4 Exit: 1
Overflow: the queue is full.
1 Add  2 Remove  3 Show  4 Exit: 2
Removed: 10
1 Add  2 Remove  3 Show  4 Exit: 1
Value: 40
1 Add  2 Remove  3 Show  4 Exit: 3
From front to rear: [1] 20  [2] 30  [0] 40
1 Add  2 Remove  3 Show  4 Exit: 4
*/
