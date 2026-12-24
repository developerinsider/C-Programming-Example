/*******************************************************
 Statement - Swap two numbers with pointers
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

void swapCopies(int a, int b);
void swap(int *a, int *b);

int main(void)
{
    int x, y;
    clrscr();

    printf("Enter two numbers: ");
    scanf("%d %d", &x, &y);

    swapCopies(x, y);
    printf("After swapCopies(x, y): x = %d, y = %d\n", x, y);

    swap(&x, &y);
    printf("After swap(&x, &y)    : x = %d, y = %d\n", x, y);

    getch();
    return 0;
}

/* Call by value: a and b are copies, x and y stay the same */
void swapCopies(int a, int b)
{
    int temp = a;

    a = b;
    b = temp;
    printf("Inside swapCopies     : a = %d, b = %d\n", a, b);
}

/* Call by reference: a and b are the addresses of x and y */
void swap(int *a, int *b)
{
    int temp = *a;

    *a = *b;
    *b = temp;
}

/*
Output

Enter two numbers: 5 9
Inside swapCopies     : a = 9, b = 5
After swapCopies(x, y): x = 5, y = 9
After swap(&x, &y)    : x = 9, y = 5
*/
