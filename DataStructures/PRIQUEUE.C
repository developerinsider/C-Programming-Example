/*******************************************************
 Statement - Priority queue with a heap
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 15

int heap[MAX], count = 0;

void swap(int a, int b)
{
    int x = heap[a];
    heap[a] = heap[b];
    heap[b] = x;
}

/* Puts the value at the end and lets it rise */
void add(int value)
{
    int place = count, parent = (place - 1) / 2;

    heap[count++] = value;
    while (place > 0 && heap[place] > heap[parent])
    {
        swap(place, parent);
        place = parent;
        parent = (place - 1) / 2;
    }
}

/* Takes the largest value and repairs the heap */
int take(void)
{
    int largest = heap[0], place = 0, child = 1;

    heap[0] = heap[--count];
    while (child < count)
    {
        if (child + 1 < count && heap[child + 1] > heap[child])
            child++;    /* the larger one of the two children */
        if (heap[place] >= heap[child])
            break;
        swap(place, child);
        place = child;
        child = 2 * place + 1;
    }
    return largest;
}

int main(void)
{
    int choice, value, i;
    clrscr();

    do
    {
        printf("1 Add  2 Take the largest  3 Show  4 Exit: ");
        if (scanf("%d", &choice) != 1)
            choice = 4;    /* a letter also ends the program */

        if (choice == 1 && count == MAX)
            printf("The queue is full.\n");
        else if (choice == 1)
        {
            printf("Priority: ");
            scanf("%d", &value);
            add(value);
        }
        else if ((choice == 2 || choice == 3) && count == 0)
            printf("The queue is empty.\n");
        else if (choice == 2)
            printf("Taken: %d\n", take());
        else if (choice == 3)
        {
            printf("Array:");
            for (i = 0; i < count; i++)
                printf(" %d", heap[i]);
            printf("\n");
        }
    } while (choice != 4);

    getch();
    return 0;
}

/*
Output

1 Add  2 Take the largest  3 Show  4 Exit: 1
Priority: 20
1 Add  2 Take the largest  3 Show  4 Exit: 1
Priority: 50
1 Add  2 Take the largest  3 Show  4 Exit: 1
Priority: 30
1 Add  2 Take the largest  3 Show  4 Exit: 1
Priority: 70
1 Add  2 Take the largest  3 Show  4 Exit: 3
Array: 70 50 30 20
1 Add  2 Take the largest  3 Show  4 Exit: 2
Taken: 70
1 Add  2 Take the largest  3 Show  4 Exit: 3
Array: 50 20 30
1 Add  2 Take the largest  3 Show  4 Exit: 2
Taken: 50
1 Add  2 Take the largest  3 Show  4 Exit: 4
*/
