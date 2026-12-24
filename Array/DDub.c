/*******************************************************
 Statement - Delete duplicate elements from an array
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 20

int main(void)
{
    int number[MAX];
    int size, i, j, k;
    clrscr();

    printf("How many numbers (1 to %d)? ", MAX);
    scanf("%d", &size);
    if (size < 1 || size > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }

    printf("Enter %d numbers: ", size);
    for (i = 0; i < size; i++)
    {
        scanf("%d", &number[i]);
    }

    for (i = 0; i < size; i++)
    {
        j = i + 1;
        while (j < size)
        {
            if (number[j] == number[i])
            {
                /* Close the gap: move the rest to the left */
                for (k = j; k < size - 1; k++)
                {
                    number[k] = number[k + 1];
                }
                size--;
            }
            else
            {
                j++;
            }
        }
    }

    printf("Without duplicates: ");
    for (i = 0; i < size; i++)
    {
        printf("%d ", number[i]);
    }

    getch();
    return 0;
}

/*
Output

How many numbers (1 to 20)? 7
Enter 7 numbers: 1 2 2 3 1 4 3
Without duplicates: 1 2 3 4
*/
