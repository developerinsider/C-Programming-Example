/*******************************************************
 Statement - Read a text file and print it
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    FILE *file;
    char name[80];
    int c;
    clrscr();

    printf("Enter the name of a text file: ");
    scanf("%79s", name);

    file = fopen(name, "r");
    if (file == NULL)
    {
        printf("Cannot open %s\n", name);
        getch();
        return 1;
    }

    /* c is an int, because EOF (the end of the file)
       is not a character */
    while ((c = fgetc(file)) != EOF)
    {
        putchar(c);
    }

    fclose(file);
    getch();
    return 0;
}

/*
Output

Run 1
Enter the name of a text file: EMP.TXT
Name   : Asha
Age    : 25
Salary : 25000.00

Run 2
Enter the name of a text file: NOFILE.TXT
Cannot open NOFILE.TXT
*/
