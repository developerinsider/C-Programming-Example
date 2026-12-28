/*******************************************************
 Statement - Stack with push and pop in an array
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

/* A small stack, so that you soon see a full one */
#define SIZE 3

struct stack
{
    int item[SIZE];
    int top;        /* index of the top value, -1 if empty */
};

int isEmpty(struct stack *s);
int isFull(struct stack *s);
void push(struct stack *s, int value);
int pop(struct stack *s);
void show(struct stack *s);

int main(void)
{
    struct stack numbers;
    int choice, value;
    clrscr();

    numbers.top = -1;
    do
    {
        printf("1 Push  2 Pop  3 Show  4 Exit: ");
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
                    printf("Overflow: the stack is full.\n");
                }
                else
                {
                    printf("Value: ");
                    scanf("%d", &value);
                    push(&numbers, value);
                }
                break;
            case 2:
                if (isEmpty(&numbers))
                {
                    printf("Underflow: the stack is empty.\n");
                }
                else
                {
                    printf("Popped: %d\n", pop(&numbers));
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

int isEmpty(struct stack *s)
{
    return s->top == -1;
}

int isFull(struct stack *s)
{
    return s->top == SIZE - 1;
}

/* Puts a value on top */
void push(struct stack *s, int value)
{
    s->top++;
    s->item[s->top] = value;
}

/* Takes the top value away and returns it */
int pop(struct stack *s)
{
    int value = s->item[s->top];

    s->top--;
    return value;
}

void show(struct stack *s)
{
    int i;

    if (isEmpty(s))
    {
        printf("The stack is empty.\n");
        return;
    }

    printf("From top to bottom: ");
    for (i = s->top; i >= 0; i--)
    {
        printf("%d ", s->item[i]);
    }
    printf("\n");
}

/*
Output

1 Push  2 Pop  3 Show  4 Exit: 1
Value: 10
1 Push  2 Pop  3 Show  4 Exit: 1
Value: 20
1 Push  2 Pop  3 Show  4 Exit: 1
Value: 30
1 Push  2 Pop  3 Show  4 Exit: 1
Overflow: the stack is full.
1 Push  2 Pop  3 Show  4 Exit: 3
From top to bottom: 30 20 10
1 Push  2 Pop  3 Show  4 Exit: 2
Popped: 30
1 Push  2 Pop  3 Show  4 Exit: 2
Popped: 20
1 Push  2 Pop  3 Show  4 Exit: 2
Popped: 10
1 Push  2 Pop  3 Show  4 Exit: 2
Underflow: the stack is empty.
1 Push  2 Pop  3 Show  4 Exit: 4
*/
