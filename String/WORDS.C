/*******************************************************
 Statement - Count the words in a string
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <ctype.h>
#include <conio.h>

int countWords(char text[]);

int main(void)
{
    char text[80];
    clrscr();

    printf("Enter a sentence: ");
    fgets(text, sizeof(text), stdin);

    printf("Number of words: %d\n", countWords(text));

    getch();
    return 0;
}

int countWords(char text[])
{
    int i, words = 0;

    for (i = 0; text[i] != '\0'; i++)
    {
        /* A word begins at the start of the text or after
           a space */
        if (!isspace(text[i]) && (i == 0 || isspace(text[i - 1])))
        {
            words++;
        }
    }

    return words;
}

/*
Output

Enter a sentence: Learn  to   code in C
Number of words: 5
*/
