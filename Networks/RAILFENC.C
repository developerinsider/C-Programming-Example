/*******************************************************
 Statement - Rail fence cipher: write a text in a zigzag
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <string.h>
#include <conio.h>

#define MAX 60

/* The rail of place i: 0 1 2 1 0 1 2 1 ... with 3 rails */
int railOf(int i, int rails)
{
    int place = i % (2 * rails - 2);
    return place < rails ? place : 2 * rails - 2 - place;
}

int main(void)
{
    char text[MAX + 1], code[MAX + 1], back[MAX + 1];
    int rails, rail, i, n = 0, length;
    clrscr();

    printf("Text: ");
    scanf(" %60[^\n]", text);
    printf("Rails (2 to 6): ");
    scanf("%d", &rails);
    if (rails < 2 || rails > 6)
    {
        printf("Please enter 2 to 6.\n");
        getch();
        return 0;
    }
    length = (int)strlen(text);

    printf("\n");
    for (rail = 0; rail < rails; rail++)
    {
        for (i = 0; i < length; i++)
        {
            if (railOf(i, rails) == rail)
            {
                printf("%c", text[i]);
                code[n++] = text[i];
            }
            else
                printf(".");
        }
        printf("\n");
    }
    code[n] = '\0';
    printf("\nEncrypted: %s\n", code);

    /* Put the letters back into the same places */
    n = 0;
    for (rail = 0; rail < rails; rail++)
        for (i = 0; i < length; i++)
            if (railOf(i, rails) == rail)
                back[i] = code[n++];
    back[length] = '\0';
    printf("Decrypted: %s\n", back);

    getch();
    return 0;
}

/*
Output

Text: WEAREDISCOVEREDFLEEATONCE
Rails (2 to 6): 3

W...E...C...R...L...T...E
.E.R.D.S.O.E.E.F.E.A.O.C.
..A...I...V...D...E...N..

Encrypted: WECRLTEERDSOEEFEAOCAIVDEN
Decrypted: WEAREDISCOVEREDFLEEATONCE
*/
