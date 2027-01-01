/*******************************************************
 Statement - Find the roots of a quadratic equation
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>
#include <math.h>

int main(void)
{
    double a, b, c, d, real, part;
    clrscr();

    printf("Equation: a*x*x + b*x + c = 0\n");
    printf("Enter a, b and c: ");
    scanf("%lf %lf %lf", &a, &b, &c);

    if (a == 0)
    {
        printf("With a = 0, it is not quadratic.\n");
        getch();
        return 0;
    }

    /* The discriminant says what kind of roots there are */
    d = b * b - 4 * a * c;
    real = -b / (2 * a);
    if (real == 0)
    {
        real = 0;               /* never print -0.00 */
    }

    if (d > 0)
    {
        part = sqrt(d) / (2 * a);
        printf("Two different real roots:\n");
        printf("x1 = %.2f\n", real + part);
        printf("x2 = %.2f\n", real - part);
    }
    else if (d == 0)
    {
        printf("Two equal real roots:\n");
        printf("x1 = x2 = %.2f\n", real);
    }
    else
    {
        part = sqrt(-d) / (2 * fabs(a));
        printf("Two complex roots:\n");
        printf("x1 = %.2f + %.2fi\n", real, part);
        printf("x2 = %.2f - %.2fi\n", real, part);
    }

    getch();
    return 0;
}

/*
Output

Run 1
Equation: a*x*x + b*x + c = 0
Enter a, b and c: 1 -5 6
Two different real roots:
x1 = 3.00
x2 = 2.00

Run 2
Equation: a*x*x + b*x + c = 0
Enter a, b and c: 1 2 5
Two complex roots:
x1 = -1.00 + 2.00i
x2 = -1.00 - 2.00i
*/
