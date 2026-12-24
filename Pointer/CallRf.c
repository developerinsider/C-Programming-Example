/*******************************************************
 Statement - Add two numbers with call by reference
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

void add(int a, int b, long *sum);

int main(void)
{
    int first, second;
    long sum;
    clrscr();

    printf("Enter two numbers: ");
    scanf("%d %d", &first, &second);

    /* &sum is the address of sum, so add() can change sum */
    add(first, second, &sum);

    printf("%d + %d = %ld\n", first, second, sum);

    getch();
    return 0;
}

void add(int a, int b, long *sum)
{
    *sum = (long)a + b;
}

/*
Output

Enter two numbers: 30000 10000
30000 + 10000 = 40000
*/
