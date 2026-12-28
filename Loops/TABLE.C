/*******************************************************
 Statement - Print the multiplication table of a number
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    long number;
    int i;
    clrscr();

    printf("Enter a number: ");
    scanf("%ld", &number);

    /* %2d and %3ld keep the columns straight */
    for (i = 1; i <= 10; i++)
    {
        printf("%ld x %2d = %3ld\n", number, i, number * i);
    }

    getch();
    return 0;
}

/*
Output

Enter a number: 12
12 x  1 =  12
12 x  2 =  24
12 x  3 =  36
12 x  4 =  48
12 x  5 =  60
12 x  6 =  72
12 x  7 =  84
12 x  8 =  96
12 x  9 = 108
12 x 10 = 120
*/
