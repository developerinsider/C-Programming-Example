/*******************************************************
 Statement - Find the largest of three numbers
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int a, b, c, largest;
    clrscr();

    printf("Enter three numbers: ");
    scanf("%d %d %d", &a, &b, &c);

    /* Start with the first number and replace it
       when a larger one is found */
    largest = a;
    if (b > largest)
    {
        largest = b;
    }
    if (c > largest)
    {
        largest = c;
    }

    printf("The largest number is %d\n", largest);

    getch();
    return 0;
}

/*
Output

Enter three numbers: 12 45 7
The largest number is 45
*/
