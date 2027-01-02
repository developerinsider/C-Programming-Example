/*******************************************************
 Statement - Diffie-Hellman: agree on a secret key in public
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

/* base to the power of exponent, always modulo p */
long power(long base, long exponent, long p)
{
    long result = 1;

    for (base = base % p; exponent > 0; exponent = exponent / 2)
    {
        if (exponent % 2 == 1)
            result = result * base % p;
        base = base * base % p;
    }
    return result;
}

int main(void)
{
    long p, g, a, b, fromAsha, fromRavi;
    clrscr();

    printf("Everybody may know p and g: ");
    scanf("%ld %ld", &p, &g);
    if (p < 3 || p > 46000L || g < 2 || g >= p)
    {
        printf("p goes from 3 to 46000, and g is smaller.\n");
        getch();
        return 0;
    }
    printf("Asha's secret number: ");
    scanf("%ld", &a);
    printf("Ravi's secret number: ");
    scanf("%ld", &b);

    fromAsha = power(g, a, p);
    fromRavi = power(g, b, p);
    printf("\nAsha sends %ld^%ld mod %ld = %ld\n", g, a, p,
           fromAsha);
    printf("Ravi sends %ld^%ld mod %ld = %ld\n", g, b, p, fromRavi);

    printf("\nAsha calculates %ld^%ld mod %ld = %ld\n", fromRavi,
           a, p, power(fromRavi, a, p));
    printf("Ravi calculates %ld^%ld mod %ld = %ld\n", fromAsha, b,
           p, power(fromAsha, b, p));

    getch();
    return 0;
}

/*
Output

Everybody may know p and g: 23 5
Asha's secret number: 6
Ravi's secret number: 15

Asha sends 5^6 mod 23 = 8
Ravi sends 5^15 mod 23 = 19

Asha calculates 19^6 mod 23 = 2
Ravi calculates 8^15 mod 23 = 2
*/
