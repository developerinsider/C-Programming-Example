/*******************************************************
 Statement - Check whether a number is greater than 100
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int number;
    clrscr();

    printf("Enter a number: ");
    scanf("%d", &number);

    if (number > 100)
    {
        printf("%d is greater than 100.\n", number);
    }
    else if (number == 100)
    {
        printf("The number is exactly 100.\n");
    }
    else
    {
        printf("%d is less than 100.\n", number);
    }

    getch();
    return 0;
}

/*
Output

Run 1
Enter a number: 150
150 is greater than 100.

Run 2
Enter a number: 42
42 is less than 100.
*/
