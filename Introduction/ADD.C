/*******************************************************
 Statement - Add two numbers
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int first, second, sum;
    clrscr();

    printf("Enter two numbers: ");
    scanf("%d %d", &first, &second);

    sum = first + second;

    printf("%d + %d = %d\n", first, second, sum);

    getch();
    return 0;
}

/*
Output

Enter two numbers: 2 3
2 + 3 = 5
*/
