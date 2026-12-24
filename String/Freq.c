/*******************************************************
 Statement - Find the frequency of each letter in a text
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <ctype.h>
#include <conio.h>

int main(void)
{
    char text[100];
    int count[26] = {0};
    int i;
    clrscr();

    printf("Enter a text: ");
    fgets(text, sizeof(text), stdin);

    for (i = 0; text[i] != '\0'; i++)
    {
        /* 'a' - 'a' is 0, 'b' - 'a' is 1, and so on */
        if (isalpha(text[i]))
        {
            count[tolower(text[i]) - 'a']++;
        }
    }

    for (i = 0; i < 26; i++)
    {
        if (count[i] > 0)
        {
            printf("%c = %d\n", 'a' + i, count[i]);
        }
    }

    getch();
    return 0;
}

/*
Output

Enter a text: Hello World
d = 1
e = 1
h = 1
l = 3
o = 2
r = 1
w = 1
*/
