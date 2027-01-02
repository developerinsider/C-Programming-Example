/*******************************************************
 Statement - RSA: encrypt with one key, decrypt with the other
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <string.h>
#include <conio.h>

int isPrime(long n)
{
    long i;
    for (i = 2; i * i <= n; i++)
        if (n % i == 0)
            return 0;
    return n > 1;
}

long gcd(long a, long b)
{
    return b == 0 ? a : gcd(b, a % b);
}

/* base to the power of exponent, always modulo n */
long power(long base, long exponent, long n)
{
    long result = 1;

    for (base = base % n; exponent > 0; exponent = exponent / 2)
    {
        if (exponent % 2 == 1)
            result = result * base % n;
        base = base * base % n;
    }
    return result;
}

int main(void)
{
    long p, q, n, phi, e, d = 1, code[40];
    char text[41];
    int i, length;
    clrscr();

    printf("Two prime numbers p and q: ");
    scanf("%ld %ld", &p, &q);
    n = p * q;
    phi = (p - 1) * (q - 1);
    if (!isPrime(p) || !isPrime(q) || p == q ||
        n < 128 || n > 46000L)
    {
        printf("Two different primes with 128 to 46000 as "
               "product.\n");
        getch();
        return 0;
    }
    printf("n = %ld, phi = %ld\n", n, phi);

    printf("Public key e: ");
    scanf("%ld", &e);
    if (e < 2 || e >= phi || gcd(e, phi) != 1)
    {
        printf("e and phi must have no common factor.\n");
        getch();
        return 0;
    }
    /* The private key: e * d leaves 1 when divided by phi */
    while (e * d % phi != 1)
        d++;
    printf("Private key d: %ld\n\n", d);

    printf("Text: ");
    scanf(" %40[^\n]", text);
    length = (int)strlen(text);

    printf("Encrypted:");
    for (i = 0; i < length; i++)
    {
        code[i] = power(text[i], e, n);
        printf(" %ld", code[i]);
    }
    printf("\nDecrypted: ");
    for (i = 0; i < length; i++)
        printf("%c", (char)power(code[i], d, n));
    printf("\n");

    getch();
    return 0;
}

/*
Output

Two prime numbers p and q: 61 53
n = 3233, phi = 3120
Public key e: 17
Private key d: 2753

Text: Hello
Encrypted: 3000 1313 745 745 2185
Decrypted: Hello
*/
