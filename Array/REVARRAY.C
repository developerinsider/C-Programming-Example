/*******************************************************
 Statement - Reverse an array with a function
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 30

void reverse(int number[], int n);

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

    reverse(number, n);

    printf("Reversed: ");
    for (i = 0; i < n; i++)
    {
        printf("%d ", number[i]);
    }

    getch();
    return 0;
}

/* Changes the array in main. n is the number of elements. */
void reverse(int number[], int n)
{
    int left = 0;
    int right = n - 1;
    int temp;

    /* Swap the two ends, then move towards the middle */
    while (left < right)
    {
        temp = number[left];
        number[left] = number[right];
        number[right] = temp;
        left++;
        right--;
    }
}

/*
Output

How many numbers (1 to 30)? 6
Enter 6 numbers: 5 12 7 30 18 2
Reversed: 2 18 30 7 12 5
*/
