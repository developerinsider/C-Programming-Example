/*******************************************************
 Statement - Find a word in a text and replace it
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <string.h>
#include <conio.h>

#define SIZE 81

int main(void)
{
    char text[SIZE], find[SIZE], other[SIZE], result[2 * SIZE];
    char *from = text, *place;
    int count = 0, length = 0, part;
    clrscr();

    printf("Text:    ");
    scanf(" %80[^\n]", text);
    printf("Find:    ");
    scanf(" %80[^\n]", find);
    printf("Replace: ");
    scanf(" %80[^\n]", other);

    result[0] = '\0';
    while ((place = strstr(from, find)) != NULL)
    {
        part = (int)(place - from);
        if (length + part + strlen(other) >= sizeof(result))
            break;    /* the result has no room for more */

        /* The text in front of the word, then the new word */
        strncpy(result + length, from, part);
        strcpy(result + length + part, other);
        length = length + part + (int)strlen(other);
        from = place + strlen(find);
        count++;
    }

    if (length + strlen(from) < sizeof(result))
    {
        strcat(result, from);    /* the rest of the text */
        printf("\nResult:  %s\n", result);
        printf("Replaced: %d\n", count);
    }
    else
        printf("\nThe result is too long.\n");

    getch();
    return 0;
}

/*
Output

Text:    I like tea and green tea
Find:    tea
Replace: coffee

Result:  I like coffee and green coffee
Replaced: 2
*/
