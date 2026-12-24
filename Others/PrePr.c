/*******************************************************
 Statement - Use the preprocessor: constants, macros
             and conditional compilation
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define PI 3.14159
#define SQUARE(x) ((x) * (x))

/* 1 is centimeters, 0 is inches */
#define METRIC 1

#if METRIC
#define UNIT "cm"
#else
#define UNIT "inches"
#endif

/* Delete this line to remove the test output below */
#define DEBUG

int main(void)
{
    double radius, area;
    clrscr();

    printf("Enter the radius in " UNIT ": ");
    scanf("%lf", &radius);

    area = PI * SQUARE(radius);

#ifdef DEBUG
    printf("Test: radius = %.2f in line %d\n", radius, __LINE__);
#endif

    printf("Area = %.2f square " UNIT "\n", area);

    getch();
    return 0;
}

/*
Output

Enter the radius in cm: 5
Test: radius = 5.00 in line 37
Area = 78.54 square cm
*/
