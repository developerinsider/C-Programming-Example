/*******************************************************
 Statement - Compare auto, static, extern and register
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

void visit(int call);

int main(void)
{
    extern int total;     /* It is defined further down */
    register int call;    /* A wish: keep it in the processor */
    clrscr();

    for (call = 1; call <= 3; call++)
        visit(call);
    printf("\ntotal = %d\n", total);

    getch();
    return 0;
}

/* Outside of all functions: there from start to end */
int total = 0;

void visit(int call)
{
    auto int fresh = 0;   /* New in every call */
    static int kept = 0;  /* Made once, keeps its value */

    fresh++;
    kept++;
    total++;
    printf("Call %d: auto = %d, static = %d\n", call, fresh, kept);
}

/*
Output

Call 1: auto = 1, static = 1
Call 2: auto = 1, static = 2
Call 3: auto = 1, static = 3

total = 3
*/
