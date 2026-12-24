/*******************************************************
 Statement - Find the GCD and the LCM of two numbers
             with functions
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

long gcd(long a, long b);
long lcm(long a, long b);

int main(void)
{
    long a, b;
    clrscr();

    printf("Enter two positive numbers: ");
    scanf("%ld %ld", &a, &b);

    if (a < 1 || b < 1)
    {
        printf("Both numbers must be greater than 0.\n");
        getch();
        return 0;
    }

    printf("GCD = %ld\n", gcd(a, b));
    printf("LCM = %ld\n", lcm(a, b));

    getch();
    return 0;
}

/* Euclid's method: replace the pair (a, b) by (b, a % b)
   until the second number is 0 */
long gcd(long a, long b)
{
    long rest;

    while (b != 0)
    {
        rest = a % b;
        a = b;
        b = rest;
    }

    return a;
}

long lcm(long a, long b)
{
    /* Divide first, so that the result stays small */
    return a / gcd(a, b) * b;
}

/*
Output

Enter two positive numbers: 12 18
GCD = 6
LCM = 36
*/
