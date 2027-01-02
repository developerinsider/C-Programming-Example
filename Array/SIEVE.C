/*******************************************************
 Statement - Sieve of Eratosthenes: all primes up to a limit
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 1000

int main(void)
{
    char crossed[MAX + 1];
    int limit, i, k, count = 0;
    clrscr();

    printf("All primes up to (2 to %d): ", MAX);
    scanf("%d", &limit);
    if (limit < 2 || limit > MAX)
    {
        printf("Please enter 2 to %d.\n", MAX);
        getch();
        return 0;
    }

    for (i = 0; i <= limit; i++)
        crossed[i] = 0;
    for (i = 2; i * i <= limit; i++)
        if (!crossed[i])
            for (k = i * i; k <= limit; k = k + i)
                crossed[k] = 1;    /* a multiple of i */

    printf("\n");
    for (i = 2; i <= limit; i++)
    {
        if (!crossed[i])
        {
            count++;
            printf(count % 12 == 0 ? "%5d\n" : "%5d", i);
        }
    }
    printf("\n\n%d primes\n", count);

    getch();
    return 0;
}

/*
Output

All primes up to (2 to 1000): 100

    2    3    5    7   11   13   17   19   23   29   31   37
   41   43   47   53   59   61   67   71   73   79   83   89
   97

25 primes
*/
