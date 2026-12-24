/*******************************************************
 Statement - Print all leap years between two years
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int first, last, year;
    clrscr();

    printf("Enter the first year: ");
    scanf("%d", &first);

    printf("Enter the last year: ");
    scanf("%d", &last);

    printf("Leap years: ");
    for (year = first; year <= last; year++)
    {
        if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)
        {
            printf("%d ", year);
        }
    }

    getch();
    return 0;
}

/*
Output

Enter the first year: 1995
Enter the last year: 2015
Leap years: 1996 2000 2004 2008 2012
*/
