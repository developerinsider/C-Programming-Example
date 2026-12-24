/*******************************************************
 Statement - Copy the elements of one array into another
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 30

int main(void)
{
    int source[MAX], copy[MAX];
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
        scanf("%d", &source[i]);
    }

    /* An array cannot be copied with =, so we copy each element */
    for (i = 0; i < n; i++)
    {
        copy[i] = source[i];
    }

    printf("The copy holds:\n");
    for (i = 0; i < n; i++)
    {
        printf("copy[%d] = %d\n", i, copy[i]);
    }

    getch();
    return 0;
}

/*
Output

How many numbers (1 to 30)? 3
Enter 3 numbers: 10 20 30
The copy holds:
copy[0] = 10
copy[1] = 20
copy[2] = 30
*/
