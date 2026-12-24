/*******************************************************
 Statement - Find the error in a switch statement
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

/* This program prints
       Two
       Three
   but it should print only
       Two
   Find the error. The solution is in BRKFIX.C. */

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int number = 2;
    clrscr();

    switch (number)
    {
        case 1:
            printf("One\n");
        case 2:
            printf("Two\n");
        case 3:
            printf("Three\n");
    }

    getch();
    return 0;
}

/*
Output

Two
Three
*/
