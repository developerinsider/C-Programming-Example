/*******************************************************
 Statement - Evaluate a postfix expression with a stack
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <ctype.h>
#include <conio.h>

#define MAX 40

int main(void)
{
    char text[MAX + 1];
    int stack[MAX], count = 0, i = 0, j, a, b;
    clrscr();

    printf("Postfix, with spaces between the numbers:\n");
    scanf(" %40[^\n]", text);

    printf("\nRead  Stack\n");
    while (text[i] != '\0')
    {
        if (isdigit(text[i]))
        {
            /* One number can have several digits */
            a = 0;
            while (isdigit(text[i]))
                a = a * 10 + text[i++] - '0';
            stack[count++] = a;
            printf("%4d ", a);
        }
        else if (isspace(text[i]))
        {
            i++;
            continue;
        }
        else
        {
            if (count < 2)
                break;    /* an operator needs two numbers */
            b = stack[--count];
            a = stack[--count];
            if (text[i] == '+')
                a = a + b;
            else if (text[i] == '-')
                a = a - b;
            else if (text[i] == '*')
                a = a * b;
            else if (text[i] == '/' && b != 0)
                a = a / b;
            else
                break;    /* unknown sign or division by 0 */
            stack[count++] = a;
            printf("   %c ", text[i++]);
        }

        for (j = 0; j < count; j++)
            printf(" %d", stack[j]);
        printf("\n");
    }

    if (text[i] == '\0' && count == 1)
        printf("\nResult: %d\n", stack[0]);
    else
        printf("\nThis is not a correct expression.\n");

    getch();
    return 0;
}

/*
Output

Postfix, with spaces between the numbers:
5 3 + 8 2 - *

Read  Stack
   5  5
   3  5 3
   +  8
   8  8 8
   2  8 8 2
   -  8 6
   *  48

Result: 48
*/
