/*******************************************************
 Statement - Lexical analyzer: cut a line of C into tokens
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <conio.h>

#define KEYWORDS 12

const char *keyword[KEYWORDS] =
{
    "int", "float", "double", "char", "if", "else", "while",
    "for", "do", "return", "void", "switch"
};

void show(const char *kind, char *start, int length)
{
    printf("%-12s %.*s\n", kind, length, start);
}

int main(void)
{
    char line[71], *p = line, *start;
    int i, length;
    const char *kind;
    clrscr();

    printf("A line of C: ");
    scanf(" %70[^\n]", line);

    printf("\nKind         Token\n");
    while (*p != '\0')
    {
        start = p;
        if (isspace(*p))
        {
            p++;
            continue;
        }
        if (isalpha(*p) || *p == '_')        /* a name */
        {
            while (isalnum(*p) || *p == '_')
                p++;
            length = (int)(p - start);
            kind = "identifier";
            for (i = 0; i < KEYWORDS; i++)
                if ((int)strlen(keyword[i]) == length &&
                    strncmp(keyword[i], start, length) == 0)
                    kind = "keyword";
        }
        else if (isdigit(*p))                /* a number */
        {
            while (isdigit(*p) || *p == '.')
                p++;
            kind = "number";
        }
        else if (*p == '"')                  /* a text */
        {
            p++;
            while (*p != '\0' && *p != '"')
                p++;
            if (*p == '"')
                p++;
            kind = "text";
        }
        else if (strchr("+-*/%=<>!&|", *p) != NULL)
        {
            /* Two signs such as <= or ++ are one operator */
            p++;
            if (*p == '=' || (*p == *start &&
                              strchr("+-&|", *p) != NULL))
                p++;
            kind = "operator";
        }
        else
        {
            kind = strchr("(){}[];,", *p) != NULL ? "separator"
                                                   : "unknown";
            p++;
        }
        show(kind, start, (int)(p - start));
    }

    getch();
    return 0;
}

/*
Output

A line of C: if (count <= 10) total = total + 2.5;

Kind         Token
keyword      if
separator    (
identifier   count
operator     <=
number       10
separator    )
identifier   total
operator     =
identifier   total
operator     +
number       2.5
separator    ;
*/
