/*******************************************************
 Statement - Calculate the simple interest
             and the total amount
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    double principal, rate, years, interest;
    clrscr();

    printf("Principal amount: ");
    scanf("%lf", &principal);
    printf("Interest rate per year in %%: ");
    scanf("%lf", &rate);
    printf("Time in years: ");
    scanf("%lf", &years);

    /* The rate is in percent, so divide by 100 */
    interest = principal * rate * years / 100;

    printf("\nSimple interest: %.2f\n", interest);
    printf("Total amount   : %.2f\n", principal + interest);

    getch();
    return 0;
}

/*
Output

Principal amount: 10000
Interest rate per year in %: 8
Time in years: 2

Simple interest: 1600.00
Total amount   : 11600.00
*/
