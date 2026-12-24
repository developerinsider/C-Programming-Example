/*******************************************************
 Statement - Find the sum of array elements with a pointer
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define SIZE 10

int main(void)
{
    int number[SIZE];
    int *p;
    long sum = 0;
    clrscr();

    printf("Enter %d numbers: ", SIZE);

    /* The name of an array is the address of its first element.
       p++ moves the pointer to the next element. */
    for (p = number; p < number + SIZE; p++)
    {
        scanf("%d", p);
    }

    for (p = number; p < number + SIZE; p++)
    {
        sum = sum + *p;
    }

    printf("Sum = %ld\n", sum);

    getch();
    return 0;
}

/*
Output

Enter 10 numbers: 1 2 3 4 5 6 7 8 9 10
Sum = 55
*/
