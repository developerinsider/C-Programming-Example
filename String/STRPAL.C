/*******************************************************
 Statement - Check whether a text is a palindrome
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <conio.h>

int isPalindrome(char text[]);

int main(void)
{
    char text[100];
    clrscr();

    printf("Enter a text: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';

    if (isPalindrome(text))
        printf("\"%s\" is a palindrome.\n", text);
    else
        printf("\"%s\" is not a palindrome.\n", text);

    getch();
    return 0;
}

int isPalindrome(char text[])
{
    int left = 0;
    int right = (int)strlen(text) - 1;

    /* Compare from both ends until the two sides meet */
    while (left < right)
    {
        if (!isalnum(text[left]))
            left++;
        else if (!isalnum(text[right]))
            right--;
        else if (tolower(text[left]) != tolower(text[right]))
            return 0;
        else
        {
            left++;
            right--;
        }
    }

    return 1;
}

/*
Output

Run 1
Enter a text: A man, a plan, a canal: Panama
"A man, a plan, a canal: Panama" is a palindrome.

Run 2
Enter a text: Turbo
"Turbo" is not a palindrome.
*/
