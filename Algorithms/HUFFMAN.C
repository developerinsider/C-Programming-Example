/*******************************************************
 Statement - Huffman coding: short codes for frequent letters
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <string.h>
#include <conio.h>

#define LETTERS 128

/* A tree in arrays. The places from 0 to 127 are the letters. */
int weight[2 * LETTERS], left[2 * LETTERS], right[2 * LETTERS];
char code[LETTERS][30];

/* The two smallest weights that are still free */
int takeSmallest(int nodes, int used[])
{
    int i, smallest = -1;

    for (i = 0; i < nodes; i++)
        if (weight[i] > 0 && !used[i] &&
            (smallest == -1 || weight[i] < weight[smallest]))
            smallest = i;
    used[smallest] = 1;
    return smallest;
}

/* Left means 0, right means 1 */
void findCodes(int node, char way[], int length)
{
    if (node < LETTERS)
    {
        way[length] = '\0';
        strcpy(code[node], length > 0 ? way : "0");
        return;
    }
    way[length] = '0';
    findCodes(left[node], way, length + 1);
    way[length] = '1';
    findCodes(right[node], way, length + 1);
}

int main(void)
{
    char text[71], way[30];
    int used[2 * LETTERS];
    int i, different = 0, nodes = LETTERS, bits = 0, length;
    clrscr();

    printf("Text: ");
    scanf(" %70[^\n]", text);
    length = (int)strlen(text);
    for (i = 0; i < 2 * LETTERS; i++)
        weight[i] = used[i] = 0;
    for (i = 0; i < length; i++)
        if (weight[text[i] & 127]++ == 0)
            different++;

    /* Join the two rarest again and again */
    for (i = 1; i < different; i++)
    {
        left[nodes] = takeSmallest(nodes, used);
        right[nodes] = takeSmallest(nodes, used);
        weight[nodes] = weight[left[nodes]] + weight[right[nodes]];
        nodes++;
    }
    findCodes(takeSmallest(nodes, used), way, 0);

    printf("\nLetter  How often  Code\n");
    for (i = 0; i < LETTERS; i++)
    {
        if (weight[i] > 0)
        {
            printf("%4c %9d    %s\n", i, weight[i], code[i]);
            bits = bits + weight[i] * (int)strlen(code[i]);
        }
    }
    printf("\nCoded: ");
    for (i = 0; i < length; i++)
        printf("%s", code[text[i] & 127]);
    printf("\n%d bits, and %d bits before\n", bits, 8 * length);

    getch();
    return 0;
}

/*
Output

Text: mississippi

Letter  How often  Code
   i         4    11
   m         1    100
   p         2    101
   s         4    0

Coded: 100110011001110110111
21 bits, and 88 bits before
*/
