/*******************************************************
 Statement - Multiply two numbers with recursion
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

long multiply(int a, int b)
{
    long result;

    if (b == 0)
    {
        printf("%d * 0 = 0\n", a);
        return 0;
    }
    if (b < 0)
        return -multiply(a, -b);

    printf("%d * %d = %d + %d * %d\n", a, b, a, a, b - 1);
    result = a + multiply(a, b - 1);
    printf("%d * %d = %ld\n", a, b, result);
    return result;
}

int main(void)
{
    int a, b;
    clrscr();

    printf("Two numbers: ");
    scanf("%d %d", &a, &b);
    printf("\n");
    printf("\nResult: %ld\n", multiply(a, b));

    getch();
    return 0;
}

/*
Output

Two numbers: 6 4

6 * 4 = 6 + 6 * 3
6 * 3 = 6 + 6 * 2
6 * 2 = 6 + 6 * 1
6 * 1 = 6 + 6 * 0
6 * 0 = 0
6 * 1 = 6
6 * 2 = 12
6 * 3 = 18
6 * 4 = 24

Result: 24
*/
