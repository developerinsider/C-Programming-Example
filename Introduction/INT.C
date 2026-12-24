/*******************************************************
 Statement - Print the value of an integer
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int number;
    clrscr();

    printf("Enter an integer: ");
    scanf("%d", &number);

    printf("You entered %d\n", number);

    getch();
    return 0;
}

/*
Output

Enter an integer: 25
You entered 25
*/
