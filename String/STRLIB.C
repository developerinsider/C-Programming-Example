/*******************************************************
 Statement - Use the functions of string.h
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <string.h>
#include <conio.h>

int main(void)
{
    char a[40], b[40], text[80];
    clrscr();

    printf("First text : ");
    scanf(" %39[^\n]", a);
    printf("Second text: ");
    scanf(" %39[^\n]", b);

    printf("strlen: %u characters\n", (unsigned)strlen(a));

    strcpy(text, a);            /* text becomes a copy of a */
    printf("strcpy: %s\n", text);

    strcat(text, b);            /* b goes to the end of text */
    printf("strcat: %s\n", text);

    if (strcmp(a, b) == 0)
        printf("strcmp: both are equal\n");
    else if (strcmp(a, b) < 0)
        printf("strcmp: the first one comes first\n");
    else
        printf("strcmp: the second one comes first\n");

    /* These three are extras of Turbo C. They change the
       text itself, so each one works on the last result. */
    printf("strrev: %s\n", strrev(text));
    printf("strupr: %s\n", strupr(text));
    printf("strlwr: %s\n", strlwr(text));

    getch();
    return 0;
}

/*
Output

First text : Turbo C
Second text: Plus
strlen: 7 characters
strcpy: Turbo C
strcat: Turbo CPlus
strcmp: the second one comes first
strrev: sulPC obruT
strupr: SULPC OBRUT
strlwr: sulpc obrut
*/
