/*******************************************************
 Statement - FIRST and FOLLOW of a grammar
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <conio.h>

#define MAX 15
#define EMPTY '#'

char rule[MAX][21];
int rules;
char first[26][129], follow[26][129];    /* 1 if it is inside */

/* Adds a sign to a set. Returns 1 if it is new */
int put(char set[], char sign)
{
    if (set[sign & 127])
        return 0;
    set[sign & 127] = 1;
    return 1;
}

/* Adds FIRST of a text to a set. Returns 1 if the whole text
   can be empty. changed counts the new signs. */
int addFirst(char *text, char set[], int *changed)
{
    int c;

    for (; *text != '\0' && *text != EMPTY; text++)
    {
        if (!isupper(*text))
        {
            *changed = *changed + put(set, *text);
            return 0;
        }
        for (c = 33; c < 127; c++)
            if (c != EMPTY && first[*text - 'A'][c])
                *changed = *changed + put(set, (char)c);
        if (!first[*text - 'A'][EMPTY])
            return 0;
    }
    return 1;
}

void show(const char *name, char sets[26][129], char letter)
{
    int c;

    printf("%s(%c) = {", name, letter);
    for (c = 33; c < 127; c++)
        if (sets[letter - 'A'][c])
            printf(" %c", c);
    printf(" }\n");
}

int main(void)
{
    int i, c, changed;
    char *p;
    clrscr();

    printf("How many rules (1 to %d)? ", MAX);
    scanf("%d", &rules);
    if (rules < 1 || rules > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }
    printf("Rules such as E=TR, with # for empty:\n");
    for (i = 0; i < rules; i++)
    {
        scanf("%20s", rule[i]);
        if (!isupper(rule[i][0]) || rule[i][1] != '=')
        {
            printf("A rule begins with a capital letter and =.\n");
            getch();
            return 0;
        }
    }

    /* Repeat until nothing new comes */
    do
    {
        changed = 0;
        for (i = 0; i < rules; i++)
            if (addFirst(rule[i] + 2, first[rule[i][0] - 'A'],
                         &changed))
                changed = changed + put(first[rule[i][0] - 'A'],
                                        EMPTY);
    } while (changed > 0);

    put(follow[rule[0][0] - 'A'], '$');    /* the end of the text */
    do
    {
        changed = 0;
        for (i = 0; i < rules; i++)
            for (p = rule[i] + 2; *p != '\0'; p++)
                if (isupper(*p) &&
                    addFirst(p + 1, follow[*p - 'A'], &changed))
                    for (c = 33; c < 127; c++)
                        if (follow[rule[i][0] - 'A'][c])
                            changed = changed +
                                put(follow[*p - 'A'], (char)c);
    } while (changed > 0);

    printf("\n");
    for (i = 0; i < rules; i++)
        if (i == 0 || rule[i][0] != rule[i - 1][0])
            show("FIRST", first, rule[i][0]);
    printf("\n");
    for (i = 0; i < rules; i++)
        if (i == 0 || rule[i][0] != rule[i - 1][0])
            show("FOLLOW", follow, rule[i][0]);

    getch();
    return 0;
}

/*
Output

How many rules (1 to 15)? 8
Rules such as E=TR, with # for empty:
E=TR
R=+TR
R=#
T=FY
Y=*FY
Y=#
F=(E)
F=i

FIRST(E) = { ( i }
FIRST(R) = { # + }
FIRST(T) = { ( i }
FIRST(Y) = { # * }
FIRST(F) = { ( i }

FOLLOW(E) = { $ ) }
FOLLOW(R) = { $ ) }
FOLLOW(T) = { $ ) + }
FOLLOW(Y) = { $ ) + }
FOLLOW(F) = { $ ) * + }
*/
