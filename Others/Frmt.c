/*******************************************************
 Statement - Print text and numbers in columns
             with a fixed width
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define ITEMS 4

int main(void)
{
    char *name[ITEMS] = {"Notebook", "Pen",
                         "Mathematics book", "Bag"};
    float price[ITEMS] = {45.0, 10.5, 320.0, 899.99};
    int i;
    clrscr();

    /* %-12s    text on the left, at least 12 characters wide
       %-12.12s the same, but never more than 12 characters
       %8.2f    number on the right, 8 characters wide */
    printf("%-12s%8s\n", "Item", "Price");
    printf("--------------------\n");

    for (i = 0; i < ITEMS; i++)
    {
        printf("%-12.12s%8.2f\n", name[i], price[i]);
    }

    getch();
    return 0;
}

/*
Output

Item           Price
--------------------
Notebook       45.00
Pen            10.50
Mathematics   320.00
Bag           899.99
*/
