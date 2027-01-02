/*******************************************************
 Statement - Caesar cipher: move each letter in the alphabet
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <ctype.h>
#include <conio.h>

/* Moves all letters by key places. Other signs stay. */
void shift(char text[], int key)
{
    int i;

    for (i = 0; text[i] != '\0'; i++)
    {
        if (isupper(text[i]))
            text[i] = (char)((text[i] - 'A' + key) % 26 + 'A');
        else if (islower(text[i]))
            text[i] = (char)((text[i] - 'a' + key) % 26 + 'a');
    }
}

int main(void)
{
    char text[71];
    int key;
    clrscr();

    printf("Text: ");
    scanf(" %70[^\n]", text);
    printf("Key (1 to 25): ");
    scanf("%d", &key);
    if (key < 1 || key > 25)
    {
        printf("Please enter 1 to 25.\n");
        getch();
        return 0;
    }

    shift(text, key);
    printf("\nEncrypted: %s\n", text);
    shift(text, 26 - key);
    printf("Decrypted: %s\n", text);

    getch();
    return 0;
}

/*
Output

Text: Meet me at 8!
Key (1 to 25): 3

Encrypted: Phhw ph dw 8!
Decrypted: Meet me at 8!
*/
