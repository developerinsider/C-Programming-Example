/*******************************************************
 Statement - Use the functions of math.h
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>
#include <math.h>

int main(void)
{
    double x;
    clrscr();

    printf("Enter a number greater than 0: ");
    scanf("%lf", &x);
    if (x <= 0)
    {
        printf("It must be greater than 0.\n");
        getch();
        return 0;
    }

    printf("Square root   sqrt(x)     = %.4f\n", sqrt(x));
    printf("Power         pow(x, 3)   = %.4f\n", pow(x, 3));
    printf("Round up      ceil(x)     = %.4f\n", ceil(x));
    printf("Round down    floor(x)    = %.4f\n", floor(x));
    printf("Rest          fmod(x, 2)  = %.4f\n", fmod(x, 2));
    printf("No sign       fabs(-x)    = %.4f\n", fabs(-x));
    printf("Natural log   log(x)      = %.4f\n", log(x));
    printf("Log base 10   log10(x)    = %.4f\n", log10(x));
    printf("Sine          sin(x)      = %.4f\n", sin(x));

    getch();
    return 0;
}

/*
Output

Enter a number greater than 0: 7.5
Square root   sqrt(x)     = 2.7386
Power         pow(x, 3)   = 421.8750
Round up      ceil(x)     = 8.0000
Round down    floor(x)    = 7.0000
Rest          fmod(x, 2)  = 1.5000
No sign       fabs(-x)    = 7.5000
Natural log   log(x)      = 2.0149
Log base 10   log10(x)    = 0.8751
Sine          sin(x)      = 0.9380
*/
