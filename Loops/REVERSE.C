/*******************************************************
 Statement - Reverse the digits of a number
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    long number, reversed = 0;
    clrscr();

    printf("Enter a number with up to 9 digits: ");
    scanf("%ld", &number);

    if (number < -999999999L || number > 999999999L)
    {
        printf("Please enter up to 9 digits.\n");
        getch();
        return 0;
    }

    while (number != 0)
    {
        /* Make room for one more digit and add the last one */
        reversed = reversed * 10 + number % 10;
        number = number / 10;
    }

    printf("Reversed number: %ld\n", reversed);

    getch();
    return 0;
}

/*
Output

Run 1
Enter a number with up to 9 digits: 12345
Reversed number: 54321

Run 2
Enter a number with up to 9 digits: 120
Reversed number: 21
*/
