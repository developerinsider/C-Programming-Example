/*******************************************************
 Statement - Find the factorial of a number
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int number, i;
    long factorial = 1;
    clrscr();

    printf("Enter a number from 0 to 12: ");
    scanf("%d", &number);

    if (number < 0 || number > 12)
    {
        printf("Please enter a number from 0 to 12.\n");
        getch();
        return 0;
    }

    for (i = 2; i <= number; i++)
    {
        factorial = factorial * i;
    }

    printf("%d! = %ld\n", number, factorial);

    getch();
    return 0;
}

/*
Output

Enter a number from 0 to 12: 5
5! = 120
*/
