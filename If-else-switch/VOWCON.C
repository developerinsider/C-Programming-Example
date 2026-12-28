/*******************************************************
 Statement - Check whether a letter is a vowel
             or a consonant
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>
#include <ctype.h>

int main(void)
{
    char letter, small;
    clrscr();

    printf("Enter a letter: ");
    scanf("%c", &letter);

    /* E and e are the same vowel, so test only small letters */
    small = tolower(letter);

    if (small < 'a' || small > 'z')
    {
        printf("%c is not a letter.\n", letter);
    }
    else if (small == 'a' || small == 'e' || small == 'i'
             || small == 'o' || small == 'u')
    {
        printf("%c is a vowel.\n", letter);
    }
    else
    {
        printf("%c is a consonant.\n", letter);
    }

    getch();
    return 0;
}

/*
Output

Run 1
Enter a letter: E
E is a vowel.

Run 2
Enter a letter: t
t is a consonant.
*/
