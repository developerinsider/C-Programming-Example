/*******************************************************
 Statement - Use multilevel pointers
             (a pointer to a pointer to a pointer)
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int value = 2;
    int *p = &value;
    int **pp = &p;
    int ***ppp = &pp;
    clrscr();

    printf("value  = %d\n", value);
    printf("*p     = %d\n", *p);
    printf("**pp   = %d\n", **pp);
    printf("***ppp = %d\n", ***ppp);

    /* x[0] means the same as *x */
    printf("ppp[0][0][0] = %d\n", ppp[0][0][0]);

    /* All of them lead to the same variable */
    ***ppp = 10;
    printf("After ***ppp = 10, value = %d\n", value);

    getch();
    return 0;
}

/*
Output

value  = 2
*p     = 2
**pp   = 2
***ppp = 2
ppp[0][0][0] = 2
After ***ppp = 10, value = 10
*/
