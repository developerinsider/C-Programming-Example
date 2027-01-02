/*******************************************************
 Statement - Vigenere cipher: a Caesar cipher with a word as key
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <conio.h>

/* way is 1 to encrypt and -1 to decrypt */
void change(char text[], char key[], int way)
{
    int i, k = 0, move, length = (int)strlen(key);

    for (i = 0; text[i] != '\0'; i++)
    {
        if (!isalpha(text[i]))
            continue;    /* spaces stay and use no key letter */
        move = toupper(key[k % length]) - 'A';
        text[i] = (char)((toupper(text[i]) - 'A' + 26 + way * move)
                  % 26 + 'A');
        k++;
    }
}

int main(void)
{
    char text[71], key[21];
    int i;
    clrscr();

    printf("Text: ");
    scanf(" %70[^\n]", text);
    printf("Key (one word): ");
    scanf("%20s", key);
    for (i = 0; key[i] != '\0'; i++)
    {
        if (!isalpha(key[i]))
        {
            printf("The key may have only letters.\n");
            getch();
            return 0;
        }
    }

    change(text, key, 1);
    printf("\nEncrypted: %s\n", text);
    change(text, key, -1);
    printf("Decrypted: %s\n", text);

    getch();
    return 0;
}

/*
Output

Text: Attack at dawn
Key (one word): LEMON

Encrypted: LXFOPV EF RNHR
Decrypted: ATTACK AT DAWN
*/
