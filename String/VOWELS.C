/*******************************************************
 Statement - Count the vowels and consonants in a string
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <conio.h>

int main(void)
{
    char text[80];
    int i, letter;
    int vowels = 0, consonants = 0, others = 0;
    clrscr();

    printf("Enter a text: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';

    for (i = 0; text[i] != '\0'; i++)
    {
        /* Capital letters count like small ones */
        letter = tolower(text[i]);

        if (!isalpha(letter))
        {
            others++;
        }
        else if (strchr("aeiou", letter) != NULL)
        {
            vowels++;
        }
        else
        {
            consonants++;
        }
    }

    printf("Vowels: %d\n", vowels);
    printf("Consonants: %d\n", consonants);
    printf("Other characters: %d\n", others);

    getch();
    return 0;
}

/*
Output

Enter a text: Learn C in 30 days!
Vowels: 4
Consonants: 8
Other characters: 7
*/
