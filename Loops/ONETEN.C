/*******************************************************
 Statement - Print the numbers 1 to 10 with a for loop
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int i;
    clrscr();

    for (i = 1; i <= 10; i++)
    {
        printf("%d\n", i);
    }

    getch();
    return 0;
}

/*
Output

1
2
3
4
5
6
7
8
9
10
*/
