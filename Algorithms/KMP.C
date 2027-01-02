/*******************************************************
 Statement - KMP: search a word without going back in the text
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <string.h>
#include <conio.h>

int main(void)
{
    char text[71], word[31];
    int table[31], i, k, n, m, steps = 0, found = 0;
    clrscr();

    printf("Text: ");
    scanf(" %70[^\n]", text);
    printf("Word: ");
    scanf(" %30[^\n]", word);
    n = (int)strlen(text);
    m = (int)strlen(word);

    /* table[i]: how many letters at the end of the first i + 1
       letters are also the beginning of the word */
    table[0] = 0;
    k = 0;
    for (i = 1; i < m; i++)
    {
        while (k > 0 && word[i] != word[k])
            k = table[k - 1];
        if (word[i] == word[k])
            k++;
        table[i] = k;
    }
    printf("\nTable:");
    for (i = 0; i < m; i++)
        printf(" %c%d", word[i], table[i]);
    printf("\n");

    k = 0;
    for (i = 0; i < n; i++)
    {
        /* On a mistake, only the word moves. i never goes back. */
        while (k > 0 && text[i] != word[k])
        {
            k = table[k - 1];
            steps++;
        }
        steps++;
        if (text[i] == word[k])
            k++;
        if (k == m)
        {
            printf("Found at place %d\n", i - m + 2);
            found++;
            k = table[k - 1];
        }
    }
    printf("%d times, %d comparisons for %d letters\n", found,
           steps, n);

    getch();
    return 0;
}

/*
Output

Text: ababcababdababd
Word: ababd

Table: a0 b0 a1 b2 d0
Found at place 6
Found at place 11
2 times, 17 comparisons for 15 letters
*/
