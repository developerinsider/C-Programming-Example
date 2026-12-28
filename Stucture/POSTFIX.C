/*******************************************************
 Statement - Convert an infix expression to postfix
             with a stack
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <conio.h>

#define SIZE 20

struct stack
{
    char item[SIZE + 1];
    int top;        /* index of the top sign, -1 if empty */
};

void push(struct stack *s, char sign);
char pop(struct stack *s);
int level(char sign);
int toPostfix(char infix[], char postfix[]);

int main(void)
{
    char infix[80], postfix[SIZE + 1];
    clrscr();

    printf("Enter an expression: ");
    fgets(infix, sizeof(infix), stdin);
    infix[strcspn(infix, "\n")] = '\0';

    if (strlen(infix) > SIZE)
    {
        printf("Please enter at most %d characters.\n", SIZE);
    }
    else if (toPostfix(infix, postfix))
    {
        printf("Postfix: %s\n", postfix);
    }

    getch();
    return 0;
}

/* Prints every step and returns 0 if there is a mistake */
int toPostfix(char infix[], char postfix[])
{
    struct stack signs;
    char c;
    int i, length = 0;
    int open = 0;           /* open brackets */
    int wanted = 1;         /* 1: a letter or digit must come */

    signs.top = -1;
    signs.item[0] = '\0';
    printf("Read  Stack     Postfix\n");

    for (i = 0; infix[i] != '\0'; i++)
    {
        c = infix[i];
        if (c == ' ')
        {
            continue;
        }

        if (isalnum(c) && wanted)
        {
            postfix[length] = c;
            length++;
            wanted = 0;
        }
        else if (c == '(' && wanted)
        {
            push(&signs, c);
            open++;
        }
        else if (c == ')' && !wanted && open > 0)
        {
            /* Take all signs down to the opening bracket */
            while (signs.item[signs.top] != '(')
            {
                postfix[length] = pop(&signs);
                length++;
            }
            pop(&signs);
            open--;
        }
        else if (level(c) > 0 && !wanted)
        {
            /* First take the signs that calculate before c.
               Only ^ goes from right to left and waits. */
            while (c != '^' && signs.top >= 0
                   && level(signs.item[signs.top]) >= level(c))
            {
                postfix[length] = pop(&signs);
                length++;
            }
            push(&signs, c);
            wanted = 1;
        }
        else
        {
            printf("Character %d does not fit: %c\n", i + 1, c);
            return 0;
        }

        postfix[length] = '\0';
        printf("%-6c%-10s%s\n", c, signs.item, postfix);
    }

    if (open > 0)
    {
        printf("A closing bracket is missing.\n");
        return 0;
    }
    if (wanted)
    {
        printf("A letter or digit is missing at the end.\n");
        return 0;
    }

    /* The rest of the stack goes to the end */
    while (signs.top >= 0)
    {
        postfix[length] = pop(&signs);
        length++;
    }
    postfix[length] = '\0';
    return 1;
}

/* The '\0' after the top lets printf show the stack */
void push(struct stack *s, char sign)
{
    s->top++;
    s->item[s->top] = sign;
    s->item[s->top + 1] = '\0';
}

char pop(struct stack *s)
{
    char sign = s->item[s->top];

    s->item[s->top] = '\0';
    s->top--;
    return sign;
}

/* A higher level is calculated first. 0 means no sign. */
int level(char sign)
{
    switch (sign)
    {
        case '^':
            return 3;
        case '*':
        case '/':
            return 2;
        case '+':
        case '-':
            return 1;
        default:
            return 0;
    }
}

/*
Output

Run 1
Enter an expression: (A+B)*C-D^2
Read  Stack     Postfix
(     (
A     (         A
+     (+        A
B     (+        AB
)               AB+
*     *         AB+
C     *         AB+C
-     -         AB+C*
D     -         AB+C*D
^     -^        AB+C*D
2     -^        AB+C*D2
Postfix: AB+C*D2^-

Run 2
Enter an expression: A*(B+C
Read  Stack     Postfix
A               A
*     *         A
(     *(        A
B     *(        AB
+     *(+       AB
C     *(+       ABC
A closing bracket is missing.
*/
