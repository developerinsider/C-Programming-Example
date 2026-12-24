/*******************************************************
 Statement - Find the elements that are in only one
             of two arrays
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 20

int readArray(char *name, int array[]);
int contains(int array[], int size, int value);
void printMissing(int from[], int size, int other[], int otherSize);

int main(void)
{
    int a[MAX], b[MAX];
    int sizeA, sizeB;
    clrscr();

    sizeA = readArray("first", a);
    sizeB = readArray("second", b);

    printf("Only in the first array : ");
    printMissing(a, sizeA, b, sizeB);

    printf("Only in the second array: ");
    printMissing(b, sizeB, a, sizeA);

    getch();
    return 0;
}

/* Reads an array and returns how many numbers it has */
int readArray(char *name, int array[])
{
    int size, i;

    printf("Size of the %s array (1 to %d)? ", name, MAX);
    scanf("%d", &size);
    if (size < 1 || size > MAX)
    {
        printf("Size not allowed, the array stays empty.\n");
        return 0;
    }

    printf("Enter %d numbers: ", size);
    for (i = 0; i < size; i++)
        scanf("%d", &array[i]);

    return size;
}

int contains(int array[], int size, int value)
{
    int i;

    for (i = 0; i < size; i++)
    {
        if (array[i] == value)
            return 1;
    }
    return 0;
}

/* Prints each number of "from" that "other" does not have.
   The second test prints a repeated number only once. */
void printMissing(int from[], int size, int other[], int otherSize)
{
    int i;

    for (i = 0; i < size; i++)
    {
        if (!contains(other, otherSize, from[i])
            && !contains(from, i, from[i]))
            printf("%d ", from[i]);
    }
    printf("\n");
}

/*
Output

Size of the first array (1 to 20)? 5
Enter 5 numbers: 1 2 3 4 5
Size of the second array (1 to 20)? 4
Enter 4 numbers: 4 5 6 7
Only in the first array : 1 2 3
Only in the second array: 6 7
*/
