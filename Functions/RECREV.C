/*******************************************************
 Statement - Reverse a text with recursion
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <string.h>
#include <conio.h>

/* Swaps the two outer letters, then reverses what is inside */
void reverse(char text[], int left, int right)
{
    char letter;

    if (left >= right)
        return;
    letter = text[left];
    text[left] = text[right];
    text[right] = letter;
    printf("  %s\n", text);
    reverse(text, left + 1, right - 1);
}

int main(void)
{
    char text[61];
    clrscr();

    printf("Text: ");
    scanf(" %60[^\n]", text);

    printf("\n");
    reverse(text, 0, (int)strlen(text) - 1);
    printf("\nReversed: %s\n", text);

    getch();
    return 0;
}

/*
Output

Text: Turbo C

  Curbo T
  C rbouT
  C obruT

Reversed: C obruT
*/
