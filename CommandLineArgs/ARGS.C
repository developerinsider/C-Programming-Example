/*******************************************************
 Statement - Add numbers from the command line
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

int main(int argc, char *argv[])
{
    long sum = 0;
    int i;
    clrscr();

    /* argv[0] is the program itself, the numbers follow */
    if (argc < 2)
    {
        printf("Start it with numbers, for example\n");
        printf("ARGS 10 20 30\n");
        getch();
        return 1;
    }

    for (i = 1; i < argc; i++)
    {
        printf("argv[%d] = %s\n", i, argv[i]);

        /* An argument is text. atol makes a number of it. */
        sum = sum + atol(argv[i]);
    }
    printf("Sum = %ld\n", sum);

    getch();
    return 0;
}

/*
Output

Run 1
argv[1] = 10
argv[2] = 20
argv[3] = 30
Sum = 60

Run 2
Start it with numbers, for example
ARGS 10 20 30
*/
