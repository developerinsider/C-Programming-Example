/*******************************************************
 Statement - Trie: a tree of letters that finds words
             by their beginning
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <conio.h>

struct node
{
    struct node *child[26];
    int isWord;
};

struct node *newNode(void)
{
    int i;
    struct node *item = (struct node *)malloc(sizeof(struct node));

    if (item == NULL)
    {
        printf("Not enough memory.\n");
        exit(1);
    }
    for (i = 0; i < 26; i++)
        item->child[i] = NULL;
    item->isWord = 0;
    return item;
}

/* Follows the letters. Missing nodes are made if add is 1. */
struct node *walk(struct node *item, char *word, int add)
{
    int i, letter;

    for (i = 0; word[i] != '\0' && item != NULL; i++)
    {
        if (!isalpha(word[i]))
            return NULL;
        letter = tolower(word[i]) - 'a';
        if (item->child[letter] == NULL && add)
            item->child[letter] = newNode();
        item = item->child[letter];
    }
    return item;
}

/* Prints all words below this node */
int show(struct node *item, char *word, int length)
{
    int i, count = 0;

    if (item->isWord)
    {
        word[length] = '\0';
        printf(" %s", word);
        count = 1;
    }
    for (i = 0; i < 26; i++)
    {
        if (item->child[i] != NULL)
        {
            word[length] = (char)('a' + i);
            count = count + show(item->child[i], word, length + 1);
        }
    }
    return count;
}

void freeAll(struct node *item)
{
    int i;
    for (i = 0; i < 26; i++)
        if (item->child[i] != NULL)
            freeAll(item->child[i]);
    free(item);
}

int main(void)
{
    struct node *root = newNode(), *found;
    char word[21];
    int i;
    clrscr();

    printf("Type words, a dot ends the list:\n");
    while (scanf("%20s", word) == 1 && word[0] != '.')
    {
        found = walk(root, word, 1);
        if (found != NULL)
            found->isWord = 1;
    }

    printf("\nBeginning of a word, a dot ends the program: ");
    while (scanf("%20s", word) == 1 && word[0] != '.')
    {
        found = walk(root, word, 0);
        for (i = 0; word[i] != '\0'; i++)
            word[i] = (char)tolower(word[i]);
        printf("Found:");
        if (found == NULL)
            printf(" nothing\n");
        else
            printf(" (%d words)\n", show(found, word, i));
        printf("Beginning of a word: ");
    }

    freeAll(root);
    getch();
    return 0;
}

/*
Output

Type words, a dot ends the list:
car card care cat dog .

Beginning of a word, a dot ends the program: car
Found: car card care (3 words)
Beginning of a word: ca
Found: car card care cat (4 words)
Beginning of a word: x
Found: nothing
Beginning of a word: .
*/
