/*******************************************************
 Statement - Make a simple calculator with switch
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    double first, second;
    char op;
    clrscr();

    printf("Enter a calculation, for example 12 * 5: ");
    scanf("%lf %c %lf", &first, &op, &second);

    switch (op)
    {
        case '+':
            printf("Result = %.2f\n", first + second);
            break;
        case '-':
            printf("Result = %.2f\n", first - second);
            break;
        case '*':
            printf("Result = %.2f\n", first * second);
            break;
        case '/':
            if (second == 0)
                printf("You cannot divide by zero.\n");
            else
                printf("Result = %.2f\n", first / second);
            break;
        default:
            printf("Please use +, -, * or /.\n");
            break;
    }

    getch();
    return 0;
}

/*
Output

Run 1
Enter a calculation, for example 12 * 5: 12 * 5
Result = 60.00

Run 2
Enter a calculation, for example 12 * 5: 7 / 0
You cannot divide by zero.
*/
