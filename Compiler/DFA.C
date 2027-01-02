/*******************************************************
 Statement - DFA: a machine with states that reads a text
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <string.h>
#include <conio.h>

#define MAX 10

int main(void)
{
    int next[MAX][2], accept[MAX];
    int states, accepting, i, state;
    char text[41];
    clrscr();

    printf("How many states (1 to %d)? ", MAX);
    scanf("%d", &states);
    if (states < 1 || states > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }
    printf("Next state for 0 and for 1:\n");
    for (i = 0; i < states; i++)
    {
        printf("q%d: ", i);
        scanf("%d %d", &next[i][0], &next[i][1]);
        if (next[i][0] < 0 || next[i][0] >= states ||
            next[i][1] < 0 || next[i][1] >= states)
        {
            printf("There is no such state.\n");
            getch();
            return 0;
        }
        accept[i] = 0;
    }
    printf("How many states accept, and which ones? ");
    scanf("%d", &accepting);
    while (accepting-- > 0)
    {
        scanf("%d", &i);
        if (i >= 0 && i < states)
            accept[i] = 1;
    }

    printf("\nText of 0 and 1, a dot ends: ");
    while (scanf("%40s", text) == 1 && text[0] != '.')
    {
        state = 0;
        printf("q0");
        for (i = 0; text[i] == '0' || text[i] == '1'; i++)
        {
            state = next[state][text[i] - '0'];
            printf(" -%c-> q%d", text[i], state);
        }
        if (text[i] != '\0')
            printf("\nOnly 0 and 1, please.\n");
        else
            printf("\n%s\n", accept[state] ? "Accepted"
                                           : "Not accepted");
        printf("Text: ");
    }

    getch();
    return 0;
}

/*
Output

How many states (1 to 10)? 3
Next state for 0 and for 1:
q0: 0 1
q1: 2 0
q2: 1 2
How many states accept, and which ones? 1 0

Text of 0 and 1, a dot ends: 110
q0 -1-> q1 -1-> q0 -0-> q0
Accepted
Text: 101
q0 -1-> q1 -0-> q2 -1-> q2
Not accepted
Text: .
*/
