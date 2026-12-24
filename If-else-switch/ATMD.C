/*******************************************************
 Statement - Count the notes an ATM pays out
             with notes of 1000, 500 and 100
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

/* Notes of each kind in the machine. The L makes them long:
   in Turbo C++ an int ends at 32767. */
#define STOCK_1000 1000L
#define STOCK_500  1000L
#define STOCK_100  1000L

int main(void)
{
    long amount, rest, total;
    long thousands, fiveHundreds, hundreds;
    clrscr();

    printf("Enter an amount (a multiple of 100): ");
    scanf("%ld", &amount);

    total = STOCK_1000 * 1000 + STOCK_500 * 500 + STOCK_100 * 100;

    if (amount <= 0 || amount % 100 != 0)
    {
        printf("Please enter a multiple of 100.\n");
    }
    else if (amount > total)
    {
        printf("Sorry, the machine holds only %ld.\n", total);
    }
    else
    {
        rest = amount;

        /* Use the largest notes first, but not more than we have */
        thousands = rest / 1000;
        if (thousands > STOCK_1000)
            thousands = STOCK_1000;
        rest = rest - thousands * 1000;

        fiveHundreds = rest / 500;
        if (fiveHundreds > STOCK_500)
            fiveHundreds = STOCK_500;
        rest = rest - fiveHundreds * 500;

        hundreds = rest / 100;

        printf("Notes of 1000: %ld\n", thousands);
        printf("Notes of  500: %ld\n", fiveHundreds);
        printf("Notes of  100: %ld\n", hundreds);
    }

    getch();
    return 0;
}

/*
Output

Run 1
Enter an amount (a multiple of 100): 2800
Notes of 1000: 2
Notes of  500: 1
Notes of  100: 3

Run 2
Enter an amount (a multiple of 100): 27200
Notes of 1000: 27
Notes of  500: 0
Notes of  100: 2
*/
