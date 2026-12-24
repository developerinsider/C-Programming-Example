/*******************************************************
 Statement - Read 10 numbers and swap the 3rd
             with the 4th, using pointers
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define SIZE 10

void swap(int *first, int *second);

int main(void)
{
    int number[SIZE];
    int i;
    clrscr();

    printf("Enter %d numbers: ", SIZE);
    for (i = 0; i < SIZE; i++)
    {
        scanf("%d", &number[i]);
    }

    /* The index starts at 0, so the 3rd element has index 2 */
    swap(&number[2], &number[3]);

    printf("After the swap: ");
    for (i = 0; i < SIZE; i++)
    {
        printf("%d ", number[i]);
    }

    getch();
    return 0;
}

void swap(int *first, int *second)
{
    int temp = *first;

    *first = *second;
    *second = temp;
}

/*
Output

Enter 10 numbers: 10 20 30 40 50 60 70 80 90 100
After the swap: 10 20 40 30 50 60 70 80 90 100
*/
