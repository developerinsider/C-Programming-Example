/*******************************************************
 Statement - Convert a temperature from Celsius
             to Fahrenheit
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    double celsius, fahrenheit;
    clrscr();

    printf("Temperature in Celsius: ");
    scanf("%lf", &celsius);

    /* Fahrenheit = Celsius x 9 / 5 + 32 */
    fahrenheit = celsius * 9 / 5 + 32;

    printf("%.1f C = %.1f F\n", celsius, fahrenheit);

    getch();
    return 0;
}

/*
Output

Run 1
Temperature in Celsius: 37
37.0 C = 98.6 F

Run 2
Temperature in Celsius: -40
-40.0 C = -40.0 F
*/
