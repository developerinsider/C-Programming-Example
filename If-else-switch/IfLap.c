/*******************************************************
 Statement - Check whether a year is a leap year
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int year;
    clrscr();

    printf("Enter a year: ");
    scanf("%d", &year);

    if (year % 400 == 0)
    {
        printf("%d is a leap year.\n", year);
    }
    else if (year % 100 == 0)
    {
        printf("%d is not a leap year.\n", year);
    }
    else if (year % 4 == 0)
    {
        printf("%d is a leap year.\n", year);
    }
    else
    {
        printf("%d is not a leap year.\n", year);
    }

    getch();
    return 0;
}

/*
Output

Run 1
Enter a year: 2024
2024 is a leap year.

Run 2
Enter a year: 1900
1900 is not a leap year.
*/
