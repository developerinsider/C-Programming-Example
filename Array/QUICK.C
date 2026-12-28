/*******************************************************
 Statement - Sort an array with quick sort
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 15

void quickSort(int number[], int low, int high);
int partition(int number[], int low, int high);
void swap(int *a, int *b);
void printPart(int number[], int low, int high, int place);

int main(void)
{
    int number[MAX];
    int n, i;
    clrscr();

    printf("How many numbers (1 to %d)? ", MAX);
    scanf("%d", &n);
    if (n < 1 || n > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }

    printf("Enter %d numbers: ", n);
    for (i = 0; i < n; i++)
    {
        scanf("%d", &number[i]);
    }

    printf("Every step, with the pivot in brackets:\n");
    quickSort(number, 0, n - 1);

    printf("Sorted: ");
    for (i = 0; i < n; i++)
    {
        printf("%d ", number[i]);
    }

    getch();
    return 0;
}

/* Sorts the part of the array from low to high */
void quickSort(int number[], int low, int high)
{
    int place;

    /* A part with one number or none is sorted already */
    if (low >= high)
    {
        return;
    }

    place = partition(number, low, high);
    printPart(number, low, high, place);

    quickSort(number, low, place - 1);
    quickSort(number, place + 1, high);
}

/* Brings the pivot to its final place and returns this place */
int partition(int number[], int low, int high)
{
    int pivot = number[high];
    int place = low;
    int i;

    /* Collect the numbers below the pivot on the left side */
    for (i = low; i < high; i++)
    {
        if (number[i] < pivot)
        {
            swap(&number[i], &number[place]);
            place++;
        }
    }

    /* The pivot goes directly after them */
    swap(&number[place], &number[high]);
    return place;
}

void swap(int *a, int *b)
{
    int temp = *a;

    *a = *b;
    *b = temp;
}

void printPart(int number[], int low, int high, int place)
{
    int i;

    /* Empty columns for the numbers on the left of this part */
    for (i = 0; i < low; i++)
    {
        printf("    ");
    }

    for (i = low; i <= high; i++)
    {
        if (i == place)
        {
            printf("[%2d]", number[i]);
        }
        else
        {
            printf(" %2d ", number[i]);
        }
    }
    printf("\n");
}

/*
Output

How many numbers (1 to 15)? 8
Enter 8 numbers: 45 12 78 3 56 23 9 34
Every step, with the pivot in brackets:
 12   3  23   9 [34] 78  45  56
  3 [ 9] 23  12
        [12] 23
                     45 [56] 78
Sorted: 3 9 12 23 34 45 56 78
*/
