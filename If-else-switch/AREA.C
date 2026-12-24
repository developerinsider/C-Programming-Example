/*******************************************************
 Statement - Find the area of a circle, rectangle,
             triangle or square
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define PI 3.14159

int main(void)
{
    int figure;
    float side, base, length, width, height, radius;
    clrscr();

    printf("1. Circle\n");
    printf("2. Rectangle\n");
    printf("3. Triangle\n");
    printf("4. Square\n");
    printf("Choose a figure (1 to 4): ");
    scanf("%d", &figure);

    switch (figure)
    {
        case 1:
            printf("Enter the radius: ");
            scanf("%f", &radius);
            printf("Area = %.2f\n", PI * radius * radius);
            break;

        case 2:
            printf("Enter the length and the width: ");
            scanf("%f %f", &length, &width);
            printf("Area = %.2f\n", length * width);
            break;

        case 3:
            printf("Enter the base and the height: ");
            scanf("%f %f", &base, &height);
            printf("Area = %.2f\n", 0.5 * base * height);
            break;

        case 4:
            printf("Enter the side: ");
            scanf("%f", &side);
            printf("Area = %.2f\n", side * side);
            break;

        default:
            printf("Please choose a number from 1 to 4.\n");
            break;
    }

    getch();
    return 0;
}

/*
Output

Run 1
1. Circle
2. Rectangle
3. Triangle
4. Square
Choose a figure (1 to 4): 1
Enter the radius: 7
Area = 153.94

Run 2
1. Circle
2. Rectangle
3. Triangle
4. Square
Choose a figure (1 to 4): 3
Enter the base and the height: 5 7
Area = 17.50
*/
