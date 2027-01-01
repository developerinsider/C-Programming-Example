/*******************************************************
 Statement - Heap sort
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 20

int a[MAX], count;

void swap(int i, int j)
{
    int x = a[i];
    a[i] = a[j];
    a[j] = x;
}

/* Lets a number sink until both children are smaller */
void sink(int place, int size)
{
    int child = 2 * place + 1;

    while (child < size)
    {
        if (child + 1 < size && a[child + 1] > a[child])
            child++;
        if (a[place] >= a[child])
            return;
        swap(place, child);
        place = child;
        child = 2 * place + 1;
    }
}

/* The sorted part stands behind the line */
void show(int size)
{
    int i;
    for (i = 0; i < count; i++)
        printf(i == size && i > 0 ? " |%3d" : "%3d", a[i]);
    printf("\n");
}

int main(void)
{
    int i;
    clrscr();

    printf("How many numbers (1 to %d)? ", MAX);
    scanf("%d", &count);
    if (count < 1 || count > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }
    printf("Numbers: ");
    for (i = 0; i < count; i++)
        scanf("%d", &a[i]);

    for (i = count / 2 - 1; i >= 0; i--)
        sink(i, count);
    printf("\nHeap:\n");
    show(count);

    printf("\nSort:\n");
    for (i = count - 1; i > 0; i--)
    {
        swap(0, i);    /* the largest one goes to the end */
        sink(0, i);
        show(i);
    }

    getch();
    return 0;
}

/*
Output

How many numbers (1 to 20)? 7
Numbers: 12 5 31 8 24 17 3

Heap:
 31 24 17  8  5 12  3

Sort:
 24  8 17  3  5 12 | 31
 17  8 12  3  5 | 24 31
 12  8  5  3 | 17 24 31
  8  3  5 | 12 17 24 31
  5  3 |  8 12 17 24 31
  3 |  5  8 12 17 24 31
*/
