/*******************************************************
 Statement - Recursive descent parser for calculations
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <ctype.h>
#include <conio.h>

char line[71], *p = line;
int wrong = 0;

double expression(void);

void fail(const char *what)
{
    if (!wrong)
        printf("Error at place %d: %s\n", (int)(p - line) + 1,
               what);
    wrong = 1;
}

/* The next sign that is no space */
char look(void)
{
    while (*p == ' ')
        p++;
    return *p;
}

/* factor = number, or - factor, or ( expression ) */
double factor(void)
{
    double value = 0, part = 1;

    if (look() == '-')
    {
        p++;
        return -factor();
    }
    if (look() == '(')
    {
        p++;
        value = expression();
        if (look() == ')')
            p++;
        else
            fail("a closing bracket is missing");
        return value;
    }
    if (!isdigit(look()))
    {
        fail("a number is missing");
        return 0;
    }
    while (isdigit(*p))
        value = value * 10 + *p++ - '0';
    if (*p == '.')
        for (p++; isdigit(*p); p++)
        {
            part = part / 10;
            value = value + part * (*p - '0');
        }
    return value;
}

/* term = factor, then any number of * factor or / factor */
double term(void)
{
    double value = factor(), other;

    while (!wrong && (look() == '*' || look() == '/'))
    {
        if (*p++ == '*')
            value = value * factor();
        else
        {
            other = factor();
            if (other == 0)
                fail("division by 0");
            else
                value = value / other;
        }
    }
    return value;
}

/* expression = term, then any number of + term or - term */
double expression(void)
{
    double value = term();

    while (!wrong && (look() == '+' || look() == '-'))
    {
        if (*p++ == '+')
            value = value + term();
        else
            value = value - term();
    }
    return value;
}

int main(void)
{
    double result;
    clrscr();

    printf("Calculate: ");
    scanf(" %70[^\n]", line);

    result = expression();
    if (!wrong && look() != '\0')
        fail("this sign does not fit here");
    if (!wrong)
        printf("Result: %g\n", result);

    getch();
    return 0;
}

/*
Output

Run 1
Calculate: 2 * (3 + 4) - 10 / 4
Result: 11.5

Run 2
Calculate: 2 * (3 + 4
Error at place 11: a closing bracket is missing
*/
