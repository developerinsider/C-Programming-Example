/*******************************************************
 Statement - Length, joining, comparing and reversing of
             texts without string.h
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int length(const char text[]);
int compare(const char a[], const char b[]);
void join(char target[], const char a[], const char b[]);
void reverse(char target[], const char text[]);

int main(void)
{
    char a[40], b[40], result[80];
    int order;
    clrscr();

    printf("First text : ");
    scanf(" %39[^\n]", a);
    printf("Second text: ");
    scanf(" %39[^\n]", b);

    printf("Lengths    : %d and %d\n", length(a), length(b));

    join(result, a, b);
    printf("Joined     : %s\n", result);

    reverse(result, a);
    printf("Reversed   : %s\n", result);

    order = compare(a, b);
    if (order == 0)
        printf("Both texts are equal.\n");
    else if (order < 0)
        printf("%s comes before %s\n", a, b);
    else
        printf("%s comes before %s\n", b, a);

    getch();
    return 0;
}

/* Counts the characters before the '\0' */
int length(const char text[])
{
    int i = 0;

    while (text[i] != '\0')
        i++;
    return i;
}

/* 0 if equal, otherwise the difference of the first
   two characters that are not the same */
int compare(const char a[], const char b[])
{
    int i = 0;

    while (a[i] != '\0' && a[i] == b[i])
        i++;
    return a[i] - b[i];
}

void join(char target[], const char a[], const char b[])
{
    int i = 0, j = 0;

    while (a[j] != '\0')
        target[i++] = a[j++];
    j = 0;
    while (b[j] != '\0')
        target[i++] = b[j++];
    target[i] = '\0';
}

void reverse(char target[], const char text[])
{
    int i, last = length(text) - 1;

    for (i = 0; i <= last; i++)
        target[i] = text[last - i];
    target[i] = '\0';
}

/*
Output

First text : Turbo
Second text: Basic
Lengths    : 5 and 5
Joined     : TurboBasic
Reversed   : obruT
Basic comes before Turbo
*/
