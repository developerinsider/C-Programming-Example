/*******************************************************
 Statement - Change the type of a value with a cast
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int sum = 7, count = 2;
    float average;
    clrscr();

    /* Two whole numbers give a whole number: 3 */
    average = sum / count;
    printf("sum / count            = %.2f\n", average);

    /* The cast makes 7.0 of 7 before C divides */
    average = (float) sum / count;
    printf("(float) sum / count    = %.2f\n", average);

    /* Too late: C has divided already */
    average = (float) (sum / count);
    printf("(float) (sum / count)  = %.2f\n\n", average);

    /* A cast to int cuts the decimals off */
    printf("(int) 3.99             = %d\n", (int) 3.99);

    /* For C, a letter is a number */
    printf("(char) 65              = %c\n", (char) 65);
    printf("(int) 'A'              = %d\n", (int) 'A');

    getch();
    return 0;
}

/*
Output

sum / count            = 3.00
(float) sum / count    = 3.50
(float) (sum / count)  = 3.00

(int) 3.99             = 3
(char) 65              = A
(int) 'A'              = 65
*/
