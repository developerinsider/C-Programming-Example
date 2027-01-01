/*******************************************************
 Statement - Calculate an electricity bill with slabs
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define METER_CHARGE 100.0

int main(void)
{
    char name[30];
    int units;
    double energy, total, surcharge = 0;
    clrscr();

    printf("Name : ");
    scanf(" %29[^\n]", name);
    printf("Units: ");
    scanf("%d", &units);

    if (units < 0)
    {
        printf("The units cannot be negative.\n");
        getch();
        return 0;
    }

    /* Each slab has its own price */
    if (units <= 200)
    {
        energy = units * 0.80;
    }
    else if (units <= 300)
    {
        energy = 200 * 0.80 + (units - 200) * 0.90;
    }
    else
    {
        energy = 200 * 0.80 + 100 * 0.90 + (units - 300) * 1.00;
    }

    total = energy + METER_CHARGE;
    if (total > 400)
    {
        surcharge = total * 0.15;
    }

    printf("\nBill for %s\n", name);
    printf("Energy charge: %9.2f\n", energy);
    printf("Meter charge : %9.2f\n", METER_CHARGE);
    printf("Surcharge    : %9.2f\n", surcharge);
    printf("To pay       : %9.2f\n", total + surcharge);

    getch();
    return 0;
}

/*
Output

Run 1
Name : Asha Verma
Units: 180

Bill for Asha Verma
Energy charge:    144.00
Meter charge :    100.00
Surcharge    :      0.00
To pay       :    244.00

Run 2
Name : Ravi
Units: 450

Bill for Ravi
Energy charge:    400.00
Meter charge :    100.00
Surcharge    :     75.00
To pay       :    575.00
*/
