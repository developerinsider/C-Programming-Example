/*******************************************************
 Statement - Find the size of a union
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

union sample
{
    int number;
    float decimal;
    char letter;
};

int main(void)
{
    union sample u;
    clrscr();

    printf("number : %d bytes\n", (int)sizeof(u.number));
    printf("decimal: %d bytes\n", (int)sizeof(u.decimal));
    printf("letter : %d byte\n", (int)sizeof(u.letter));
    printf("union  : %d bytes\n\n", (int)sizeof(u));

    u.number = 25;
    printf("number  = %d\n", u.number);

    /* All members share the same memory. Writing one of them
       destroys the value of the others. */
    u.decimal = 0.2;
    printf("decimal = %.1f\n", u.decimal);
    printf("number is now %d\n", u.number);

    getch();
    return 0;
}

/*
Output

number : 2 bytes
decimal: 4 bytes
letter : 1 byte
union  : 4 bytes

number  = 25
decimal = 0.2
number is now -13107
*/
