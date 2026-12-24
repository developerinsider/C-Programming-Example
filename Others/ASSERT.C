/*******************************************************
 Statement - Stop at a mistake with assert
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <assert.h>
#include <conio.h>

int divide(int a, int b)
{
    /* Whoever calls this function must not pass a 0 */
    assert(b != 0);
    return a / b;
}

int main(void)
{
    int a, b;
    clrscr();

    printf("Enter two numbers: ");
    scanf("%d %d", &a, &b);

    printf("%d / %d = %d\n", a, b, divide(a, b));

    getch();
    return 0;
}

/*
Output

Run 1
Enter two numbers: 10 2
10 / 2 = 5

Run 2
Enter two numbers: 10 0
Assertion failed: b != 0, file assert.c, line 14
Abnormal program termination
*/
