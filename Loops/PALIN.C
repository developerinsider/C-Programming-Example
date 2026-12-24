/*******************************************************
 Statement - Reverse a number and check
             whether it is a palindrome
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    long number, rest, reversed = 0;
    clrscr();

    printf("Enter a number with up to 9 digits: ");
    scanf("%ld", &number);

    if (number < 0 || number > 999999999L)
    {
        printf("Please enter 0 to 999999999.\n");
        getch();
        return 0;
    }

    rest = number;
    while (rest > 0)
    {
        /* Take the last digit and add it to the reversed number */
        reversed = reversed * 10 + rest % 10;
        rest = rest / 10;
    }

    printf("Reversed: %ld\n", reversed);

    if (reversed == number)
    {
        printf("%ld is a palindrome.\n", number);
    }
    else
    {
        printf("%ld is not a palindrome.\n", number);
    }

    getch();
    return 0;
}

/*
Output

Run 1
Enter a number with up to 9 digits: 12321
Reversed: 12321
12321 is a palindrome.

Run 2
Enter a number with up to 9 digits: 1234
Reversed: 4321
1234 is not a palindrome.
*/
