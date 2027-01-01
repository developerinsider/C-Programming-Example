/*******************************************************
 Statement - Find out what kind of character was typed
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int c;
    clrscr();

    printf("Type a character and press Enter: ");
    c = getchar();

    if (c >= 'A' && c <= 'Z')
    {
        printf("%c is a capital letter.\n", c);
    }
    else if (c >= 'a' && c <= 'z')
    {
        printf("%c is a small letter.\n", c);
    }
    else if (c >= '0' && c <= '9')
    {
        printf("%c is a digit.\n", c);
    }
    else if (c == ' ')
    {
        printf("That is a space.\n");
    }
    else if (c == '\n')
    {
        printf("You only pressed Enter.\n");
    }
    else
    {
        printf("%c is a special character.\n", c);
    }

    printf("Its number in the computer: %d\n", c);

    getch();
    return 0;
}

/*
Output

Run 1
Type a character and press Enter: T
T is a capital letter.
Its number in the computer: 84

Run 2
Type a character and press Enter: 7
7 is a digit.
Its number in the computer: 55

Run 3
Type a character and press Enter: #
# is a special character.
Its number in the computer: 35
*/
