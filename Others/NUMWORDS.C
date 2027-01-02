/*******************************************************
 Statement - Write a number in words: lakh, crore and million
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

const char *small[20] =
{
    "zero", "one", "two", "three", "four", "five", "six",
    "seven", "eight", "nine", "ten", "eleven", "twelve",
    "thirteen", "fourteen", "fifteen", "sixteen", "seventeen",
    "eighteen", "nineteen"
};
const char *tens[10] = {"", "", "twenty", "thirty", "forty",
                        "fifty", "sixty", "seventy", "eighty",
                        "ninety"};

/* Numbers from 1 to 999 */
void below1000(int n)
{
    if (n >= 100)
    {
        printf(" %s hundred", small[n / 100]);
        n = n % 100;
    }
    if (n >= 20)
    {
        printf(" %s", tens[n / 10]);
        if (n % 10 > 0)
            printf("-%s", small[n % 10]);
    }
    else if (n > 0)
        printf(" %s", small[n]);
}

/* Prints how often the unit fits, and returns the rest */
long part(long n, long unit, const char *name)
{
    if (n >= unit)
    {
        below1000((int)(n / unit));
        printf(" %s", name);
    }
    return n % unit;
}

int main(void)
{
    long n, rest;
    clrscr();

    printf("Number (0 to 999999999): ");
    scanf("%ld", &n);
    if (n < 0 || n > 999999999L)
    {
        printf("Please enter 0 to 999999999.\n");
        getch();
        return 0;
    }
    if (n == 0)
    {
        printf("zero\n");
        getch();
        return 0;
    }

    printf("\nIndian:\n");
    rest = part(n, 10000000L, "crore");
    rest = part(rest, 100000L, "lakh");
    rest = part(rest, 1000L, "thousand");
    below1000((int)rest);

    printf("\n\nInternational:\n");
    rest = part(n, 1000000L, "million");
    rest = part(rest, 1000L, "thousand");
    below1000((int)rest);
    printf("\n");

    getch();
    return 0;
}

/*
Output

Number (0 to 999999999): 12345678

Indian:
 one crore twenty-three lakh forty-five thousand six hundred seventy-eight

International:
 twelve million three hundred forty-five thousand six hundred seventy-eight
*/
