/*******************************************************
 Statement - Check whether two words or phrases are anagrams
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <conio.h>

int isAnagram(char first[], char second[]);

int main(void)
{
    char first[100], second[100];
    clrscr();

    printf("Enter the first text : ");
    fgets(first, sizeof(first), stdin);
    first[strcspn(first, "\n")] = '\0';

    printf("Enter the second text: ");
    fgets(second, sizeof(second), stdin);
    second[strcspn(second, "\n")] = '\0';

    if (isAnagram(first, second))
        printf("\"%s\" and \"%s\" are anagrams.\n", first, second);
    else
        printf("\"%s\" and \"%s\" are not anagrams.\n",
               first, second);

    getch();
    return 0;
}

/* Capital and small letters count as the same letter.
   Spaces and other characters are ignored. */
int isAnagram(char first[], char second[])
{
    int count[26] = {0};
    int i;

    /* The first text adds its letters ... */
    for (i = 0; first[i] != '\0'; i++)
    {
        if (isalpha(first[i]))
            count[tolower(first[i]) - 'a']++;
    }

    /* ... and the second text takes them away again */
    for (i = 0; second[i] != '\0'; i++)
    {
        if (isalpha(second[i]))
            count[tolower(second[i]) - 'a']--;
    }

    for (i = 0; i < 26; i++)
    {
        if (count[i] != 0)
            return 0;
    }
    return 1;
}

/*
Output

Run 1
Enter the first text : listen
Enter the second text: silent
"listen" and "silent" are anagrams.

Run 2
Enter the first text : Dormitory
Enter the second text: Dirty room
"Dormitory" and "Dirty room" are anagrams.
*/
