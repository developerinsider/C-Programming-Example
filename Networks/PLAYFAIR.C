/*******************************************************
 Statement - Playfair cipher: encrypt pairs of letters
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <conio.h>

char square[5][5];

/* The letters of the key come first, then all others.
   I and J share one place. */
void makeSquare(char key[])
{
    char all[60], letter;
    int i, count = 0, used[26];

    strcpy(all, key);
    strcat(all, "ABCDEFGHIJKLMNOPQRSTUVWXYZ");
    for (i = 0; i < 26; i++)
        used[i] = 0;
    for (i = 0; all[i] != '\0'; i++)
    {
        letter = (char)toupper(all[i]);
        if (letter == 'J')
            letter = 'I';
        if (isalpha(letter) && !used[letter - 'A'])
        {
            used[letter - 'A'] = 1;
            square[count / 5][count % 5] = letter;
            count++;
        }
    }
}

void find(char letter, int *row, int *column)
{
    int i;
    for (i = 0; i < 25; i++)
        if (square[i / 5][i % 5] == letter)
        {
            *row = i / 5;
            *column = i % 5;
        }
}

void encryptPair(char a, char b)
{
    int r1, c1, r2, c2;

    find(a, &r1, &c1);
    find(b, &r2, &c2);
    if (r1 == r2)         /* same row: one to the right */
        printf("%c%c ", square[r1][(c1 + 1) % 5],
               square[r2][(c2 + 1) % 5]);
    else if (c1 == c2)    /* same column: one down */
        printf("%c%c ", square[(r1 + 1) % 5][c1],
               square[(r2 + 1) % 5][c2]);
    else                  /* the other corners */
        printf("%c%c ", square[r1][c2], square[r2][c1]);
}

int main(void)
{
    char key[31], text[61], clean[61];
    int i, n = 0;
    clrscr();

    printf("Key: ");
    scanf(" %30[^\n]", key);
    printf("Text: ");
    scanf(" %60[^\n]", text);

    makeSquare(key);
    printf("\n");
    for (i = 0; i < 25; i++)
        printf(i % 5 == 4 ? "%c\n" : "%c ", square[i / 5][i % 5]);

    for (i = 0; text[i] != '\0'; i++)
        if (isalpha(text[i]))
            clean[n++] = (char)(toupper(text[i]) == 'J' ? 'I'
                                : toupper(text[i]));
    clean[n] = '\0';

    printf("\nEncrypted: ");
    i = 0;
    while (i < n)
    {
        /* Two equal letters get an X between them, and a single
           letter at the end gets a Z */
        if (i + 1 == n)
            encryptPair(clean[i++], 'Z');
        else if (clean[i] == clean[i + 1])
            encryptPair(clean[i++], 'X');
        else
        {
            encryptPair(clean[i], clean[i + 1]);
            i = i + 2;
        }
    }
    printf("\n");

    getch();
    return 0;
}

/*
Output

Key: MONARCHY
Text: instruments

M O N A R
C H Y B D
E F G I K
L P Q S T
U V W X Z

Encrypted: GA TL MZ CL RQ TX
*/
