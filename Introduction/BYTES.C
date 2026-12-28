/*******************************************************
 Statement - Print the size of the basic data types
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    clrscr();

    /* sizeof gives an unsigned number. The cast to int
       makes %d right in every compiler. */
    printf("char  : %d byte\n", (int) sizeof(char));
    printf("short : %d bytes\n", (int) sizeof(short));
    printf("int   : %d bytes\n", (int) sizeof(int));
    printf("long  : %d bytes\n", (int) sizeof(long));
    printf("float : %d bytes\n", (int) sizeof(float));
    printf("double: %d bytes\n", (int) sizeof(double));

    getch();
    return 0;
}

/*
Output

char  : 1 byte
short : 2 bytes
int   : 2 bytes
long  : 4 bytes
float : 4 bytes
double: 8 bytes
*/
