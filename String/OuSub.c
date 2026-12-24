/*******************************************************
 Statement - Take a part out of a text: a substring
             from a position with a given length
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <string.h>
#include <conio.h>

int main(void)
{
    char text[100], part[100];
    int position, length, i;
    clrscr();

    printf("Enter a text: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';

    printf("Enter the position and the length: ");
    scanf("%d %d", &position, &length);

    if (position < 1 || position > (int)strlen(text) || length < 1)
    {
        printf("The text has no such part.\n");
        getch();
        return 0;
    }

    /* Stop at the end of the text, even if the length is larger */
    for (i = 0; i < length; i++)
    {
        if (text[position - 1 + i] == '\0')
        {
            break;
        }
        part[i] = text[position - 1 + i];
    }

    /* Every string in C ends with this character */
    part[i] = '\0';

    printf("Substring: %s\n", part);

    getch();
    return 0;
}

/*
Output

Enter a text: developerinsider
Enter the position and the length: 10 7
Substring: insider
*/
