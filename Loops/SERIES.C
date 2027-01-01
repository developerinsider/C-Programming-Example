/*******************************************************
 Statement - Add up three number series
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int n, i;
    long squares = 0;
    double harmonic = 0;
    double term = 1, factorials = 0;
    clrscr();

    printf("How many terms (1 to 1000)? ");
    scanf("%d", &n);
    if (n < 1 || n > 1000)
    {
        printf("Please enter 1 to 1000.\n");
        getch();
        return 0;
    }

    for (i = 1; i <= n; i++)
    {
        squares = squares + (long)i * i;

        /* 1.0 and not 1, or 1 / 2 would be 0 */
        harmonic = harmonic + 1.0 / i;

        /* 1/3! is 1/2! divided by 3 */
        term = term / i;
        factorials = factorials + term;
    }

    printf("1*1 + 2*2 + 3*3 + ...    = %ld\n", squares);
    printf("1 + 1/2 + 1/3 + ...      = %f\n", harmonic);
    printf("1/1! + 1/2! + 1/3! + ... = %f\n", factorials);

    getch();
    return 0;
}

/*
Output

How many terms (1 to 1000)? 10
1*1 + 2*2 + 3*3 + ...    = 385
1 + 1/2 + 1/3 + ...      = 2.928968
1/1! + 1/2! + 1/3! + ... = 1.718282
*/
