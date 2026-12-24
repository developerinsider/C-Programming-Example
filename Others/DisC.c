/*******************************************************
 Statement - Display the source code of the program itself
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    /* The compiler replaces __FILE__ by the file name */
    FILE *file = fopen(__FILE__, "r");
    int c;
    clrscr();

    if (file == NULL)
    {
        printf("Cannot open %s\n", __FILE__);
        getch();
        return 1;
    }

    while ((c = fgetc(file)) != EOF)
        putchar(c);

    fclose(file);
    getch();
    return 0;
}
