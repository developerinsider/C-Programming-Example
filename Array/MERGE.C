/*******************************************************
 Statement - Sort an array with merge sort
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 15

void mergeSort(int number[], int low, int high);
void merge(int number[], int low, int middle, int high);
void printPart(int number[], int low, int high);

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

    printf("Every part after its merge:\n");
    mergeSort(number, 0, n - 1);

    printf("Sorted: ");
    for (i = 0; i < n; i++)
    {
        printf("%d ", number[i]);
    }

    getch();
    return 0;
}

/* Sorts the part of the array from low to high */
void mergeSort(int number[], int low, int high)
{
    int middle;

    /* A part with one number is sorted already */
    if (low >= high)
    {
        return;
    }

    middle = low + (high - low) / 2;
    mergeSort(number, low, middle);
    mergeSort(number, middle + 1, high);

    merge(number, low, middle, high);
    printPart(number, low, high);
}

/* Joins two sorted neighbors to one sorted part */
void merge(int number[], int low, int middle, int high)
{
    int temp[MAX];
    int left = low;
    int right = middle + 1;
    int i = low;

    /* Take the smaller one of the two front numbers */
    while (left <= middle && right <= high)
    {
        if (number[left] <= number[right])
        {
            temp[i] = number[left];
            left++;
        }
        else
        {
            temp[i] = number[right];
            right++;
        }
        i++;
    }

    /* One side is empty now. Take the rest of the other one. */
    while (left <= middle)
    {
        temp[i] = number[left];
        left++;
        i++;
    }
    while (right <= high)
    {
        temp[i] = number[right];
        right++;
        i++;
    }

    for (i = low; i <= high; i++)
    {
        number[i] = temp[i];
    }
}

void printPart(int number[], int low, int high)
{
    int i;

    /* Empty columns for the numbers on the left of this part */
    for (i = 0; i < low; i++)
    {
        printf("    ");
    }

    for (i = low; i <= high; i++)
    {
        printf("%4d", number[i]);
    }
    printf("\n");
}

/*
Output

How many numbers (1 to 15)? 8
Enter 8 numbers: 45 12 78 3 56 23 9 34
Every part after its merge:
  12  45
           3  78
   3  12  45  78
                  23  56
                           9  34
                   9  23  34  56
   3   9  12  23  34  45  56  78
Sorted: 3 9 12 23 34 45 56 78
*/
