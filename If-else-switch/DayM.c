/*******************************************************
 Statement - Display the day of the week for a date
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int daysInMonth(int month, int year);
int dayOfWeek(int day, int month, int year);

int main(void)
{
    int day, month, year;
    clrscr();

    printf("Enter a date as day month year: ");
    scanf("%d %d %d", &day, &month, &year);

    if (year < 1583 || year > 9999 || month < 1 || month > 12
        || day < 1 || day > daysInMonth(month, year))
    {
        printf("This is not a valid date.\n");
        getch();
        return 0;
    }

    printf("%d/%d/%d is a ", day, month, year);

    switch (dayOfWeek(day, month, year))
    {
        case 0:
            printf("Saturday\n");
            break;
        case 1:
            printf("Sunday\n");
            break;
        case 2:
            printf("Monday\n");
            break;
        case 3:
            printf("Tuesday\n");
            break;
        case 4:
            printf("Wednesday\n");
            break;
        case 5:
            printf("Thursday\n");
            break;
        case 6:
            printf("Friday\n");
            break;
    }

    getch();
    return 0;
}

int daysInMonth(int month, int year)
{
    switch (month)
    {
        case 4:
        case 6:
        case 9:
        case 11:
            return 30;
        case 2:
            if (year % 400 == 0)
                return 29;
            if (year % 100 == 0)
                return 28;
            return year % 4 == 0 ? 29 : 28;
        default:
            return 31;
    }
}

/* Zeller's formula. 0 is Saturday, 1 is Sunday, 6 is Friday. */
int dayOfWeek(int day, int month, int year)
{
    int century, rest;

    /* January and February belong to the year before,
       as its months 13 and 14 */
    if (month < 3)
    {
        month = month + 12;
        year = year - 1;
    }

    century = year / 100;
    rest = year % 100;

    return (day + 13 * (month + 1) / 5 + rest + rest / 4
            + century / 4 + 5 * century) % 7;
}

/*
Output

Run 1
Enter a date as day month year: 24 12 2026
24/12/2026 is a Thursday

Run 2
Enter a date as day month year: 30 2 2026
This is not a valid date.
*/
