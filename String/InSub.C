/*******************************************************
 Statement - Insert a text into another text
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <string.h>
#include <conio.h>

int main(void)
{
    char text[100], insert[100], result[200];
    int position;
    clrscr();

    printf("Enter a text: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';

    printf("Enter the text to insert: ");
    fgets(insert, sizeof(insert), stdin);
    insert[strcspn(insert, "\n")] = '\0';

    printf("Insert it before character number: ");
    scanf("%d", &position);

    if (position < 1 || position > (int)strlen(text) + 1)
    {
        printf("The text has no such position.\n");
        getch();
        return 0;
    }

    /* The part before the position */
    strncpy(result, text, position - 1);
    result[position - 1] = '\0';

    /* The new text, then the rest of the old one */
    strcat(result, insert);
    strcat(result, text + position - 1);

    printf("Result: %s\n", result);

    getch();
    return 0;
}

/*
Output

Enter a text: I like games
Enter the text to insert: video
Insert it before character number: 8
Result: I like video games
*/
