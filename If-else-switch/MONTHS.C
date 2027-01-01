/*******************************************************
 Statement - Print the name of a month and its days
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int month;
    clrscr();

    printf("Number of the month (1 to 12): ");
    scanf("%d", &month);

    switch (month)
    {
        case 1:  printf("January");   break;
        case 2:  printf("February");  break;
        case 3:  printf("March");     break;
        case 4:  printf("April");     break;
        case 5:  printf("May");       break;
        case 6:  printf("June");      break;
        case 7:  printf("July");      break;
        case 8:  printf("August");    break;
        case 9:  printf("September"); break;
        case 10: printf("October");   break;
        case 11: printf("November");  break;
        case 12: printf("December");  break;
        default:
            printf("There is no month %d.\n", month);
            getch();
            return 0;
    }

    /* Several cases can share the same commands */
    switch (month)
    {
        case 4:
        case 6:
        case 9:
        case 11:
            printf(" has 30 days.\n");
            break;
        case 2:
            printf(" has 28 days, or 29 in a leap year.\n");
            break;
        default:
            printf(" has 31 days.\n");
    }

    getch();
    return 0;
}

/*
Output

Run 1
Number of the month (1 to 12): 4
April has 30 days.

Run 2
Number of the month (1 to 12): 2
February has 28 days, or 29 in a leap year.
*/
