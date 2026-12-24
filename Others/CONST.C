/*******************************************************
 Statement - Change a constant variable with a pointer
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    const int number = 10;
    int *p;
    clrscr();

    printf("Before: %d\n", number);

    /* number = 20; would be a compiler error. The pointer gets
       around it, but the C standard does not say what happens
       then. Never do this in a real program. */
    p = (int *)&number;
    *p = 20;

    printf("After : %d\n", number);

    getch();
    return 0;
}

/*
Output

Before: 10
After : 20
*/
