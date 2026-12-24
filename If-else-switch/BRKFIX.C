/*******************************************************
 Statement - Find the error in a switch statement (solution)
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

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
            break;
        case 2:
            printf("Two\n");
            break;
        case 3:
            printf("Three\n");
            break;
        default:
            printf("Another number\n");
            break;
    }

    getch();
    return 0;
}

/*
Output

Two
*/
