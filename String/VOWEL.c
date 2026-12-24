/*******************************************************
 Statement - Delete the vowels from a text
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <string.h>
#include <conio.h>

int isVowel(char c);

int main(void)
{
    char text[100];
    int i, kept = 0;
    clrscr();

    printf("Enter a text: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';

    /* Copy every character that stays to the next free place */
    for (i = 0; text[i] != '\0'; i++)
    {
        if (!isVowel(text[i]))
        {
            text[kept] = text[i];
            kept++;
        }
    }
    text[kept] = '\0';

    printf("Without vowels: %s\n", text);

    getch();
    return 0;
}

int isVowel(char c)
{
    switch (c)
    {
        case 'a': case 'e': case 'i': case 'o': case 'u':
        case 'A': case 'E': case 'I': case 'O': case 'U':
            return 1;
        default:
            return 0;
    }
}

/*
Output

Enter a text: Developer Insider
Without vowels: Dvlpr nsdr
*/
