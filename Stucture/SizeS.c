/*******************************************************
 Statement - Find the size of a structure
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

struct student
{
    int roll;
    char name[10];
    int marks;
};

int main(void)
{
    struct student s;
    clrscr();

    printf("roll     : %2d bytes\n", (int)sizeof(s.roll));
    printf("name     : %2d bytes\n", (int)sizeof(s.name));
    printf("marks    : %2d bytes\n", (int)sizeof(s.marks));
    printf("structure: %2d bytes\n", (int)sizeof(s));

    getch();
    return 0;
}

/*
Output

roll     :  2 bytes
name     : 10 bytes
marks    :  2 bytes
structure: 14 bytes
*/
