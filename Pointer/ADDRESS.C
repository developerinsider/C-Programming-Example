/*******************************************************
 Statement - Print addresses and calculate with pointers
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int numbers[5] = {10, 20, 30, 40, 50};
    int *p = numbers;           /* the address of numbers[0] */
    int *last = &numbers[4];
    int i;
    clrscr();

    printf("Address   Value\n");
    for (i = 0; i < 5; i++)
    {
        printf("%p      %d\n", (void *)(p + i), *(p + i));
    }

    p++;                        /* one element further */
    printf("After p++    : *p = %d\n", *p);

    p = p + 2;                  /* two elements further */
    printf("After p + 2  : *p = %d\n", *p);

    p--;                        /* one element back */
    printf("After p--    : *p = %d\n", *p);

    printf("last - p     : %d elements\n", (int)(last - p));
    printf("One int needs: %d bytes\n", (int)sizeof(int));

    *p = 99;                    /* changes the array itself */
    printf("numbers[2]   : %d\n", numbers[2]);

    getch();
    return 0;
}

/*
Output

Address   Value
FFEC      10
FFEE      20
FFF0      30
FFF2      40
FFF4      50
After p++    : *p = 20
After p + 2  : *p = 40
After p--    : *p = 30
last - p     : 2 elements
One int needs: 2 bytes
numbers[2]   : 99
*/
