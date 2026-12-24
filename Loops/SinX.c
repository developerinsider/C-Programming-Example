/*******************************************************
 Statement - Find sin(x) with a series and a given accuracy,
             without the library function sin()
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>
#include <math.h>

#define PI 3.14159265358979

int main(void)
{
    double degrees, accuracy, x, term, sum;
    int n = 1;
    clrscr();

    printf("Enter x in degrees: ");
    scanf("%lf", &degrees);

    printf("Enter the accuracy, for example 0.0001: ");
    scanf("%lf", &accuracy);

    if (accuracy <= 0)
    {
        printf("The accuracy must be greater than 0.\n");
        getch();
        return 0;
    }

    /* A full turn does not change sin(x), and the series
       is exact only for small angles */
    while (degrees > 180)
        degrees = degrees - 360;
    while (degrees < -180)
        degrees = degrees + 360;

    x = degrees * PI / 180;

    /* sin(x) = x - x^3/3! + x^5/5! - x^7/7! + ... */
    term = x;
    sum = x;
    while (term > accuracy || term < -accuracy)
    {
        term = -term * x * x / ((2.0 * n) * (2.0 * n + 1));
        sum = sum + term;
        n++;
    }

    printf("Sum of the series: %f (%d terms)\n", sum, n);
    printf("Library function : %f\n", sin(x));

    getch();
    return 0;
}

/*
Output

Enter x in degrees: 30
Enter the accuracy, for example 0.0001: 0.0001
Sum of the series: 0.500000 (4 terms)
Library function : 0.500000
*/
