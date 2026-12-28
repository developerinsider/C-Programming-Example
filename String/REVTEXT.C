/*******************************************************
 Statement - Reverse a string without a second array
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <string.h>
#include <conio.h>

void reverseText(char text[]);

int main(void)
{
    char text[80];
    clrscr();

    printf("Enter a text: ");
    fgets(text, sizeof(text), stdin);

    /* fgets keeps the Enter key as '\n', so cut it off */
    text[strcspn(text, "\n")] = '\0';

    reverseText(text);
    printf("Reversed: %s\n", text);

    getch();
    return 0;
}

void reverseText(char text[])
{
    int left = 0;
    int right = (int)strlen(text) - 1;
    char temp;

    /* Swap the outer letters until both sides meet */
    while (left < right)
    {
        temp = text[left];
        text[left] = text[right];
        text[right] = temp;
        left++;
        right--;
    }
}

/*
Output

Enter a text: Turbo C++ is fun
Reversed: nuf si ++C obruT
*/
