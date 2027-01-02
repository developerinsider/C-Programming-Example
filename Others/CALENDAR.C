/*******************************************************
 Statement - Print the calendar of a month
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int length[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31,
                      30, 31};
    const char *name[13] = {"", "January", "February", "March",
                            "April", "May", "June", "July",
                            "August", "September", "October",
                            "November", "December"};
    int month, year, y, m, first, day;
    clrscr();

    printf("Month and year: ");
    scanf("%d %d", &month, &year);
    if (month < 1 || month > 12 || year < 1583 || year > 9999)
    {
        printf("Month 1 to 12 and year 1583 to 9999, please.\n");
        getch();
        return 0;
    }
    if (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0))
        length[2] = 29;

    /* Zeller: the day of the week of the first day. January and
       February count as the months 13 and 14 of the year before */
    m = month < 3 ? month + 12 : month;
    y = month < 3 ? year - 1 : year;
    first = (1 + 13 * (m + 1) / 5 + y + y / 4 - y / 100 + y / 400)
            % 7;                    /* 0 is Saturday */
    first = (first + 5) % 7;        /* now 0 is Monday */

    printf("\n%s %d\n", name[month], year);
    printf(" Mo Tu We Th Fr Sa Su\n");
    for (day = 0; day < first; day++)
        printf("   ");
    for (day = 1; day <= length[month]; day++)
    {
        printf("%3d", day);
        if ((first + day) % 7 == 0)
            printf("\n");
    }
    if ((first + length[month]) % 7 != 0)
        printf("\n");

    getch();
    return 0;
}

/*
Output

Month and year: 2 2028

February 2028
 Mo Tu We Th Fr Sa Su
     1  2  3  4  5  6
  7  8  9 10 11 12 13
 14 15 16 17 18 19 20
 21 22 23 24 25 26 27
 28 29
*/
