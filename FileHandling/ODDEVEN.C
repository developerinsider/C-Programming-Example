/*******************************************************
 Statement - Put the odd and even numbers of a file into
             two files
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

void showFile(const char *name);

int main(void)
{
    FILE *data, *odd, *even;
    int number;
    clrscr();

    data = fopen("DATA", "wb");
    if (data == NULL)
    {
        printf("Cannot create DATA\n");
        getch();
        return 1;
    }
    printf("Enter numbers, 0 ends the list: ");
    while (scanf("%d", &number) == 1 && number != 0)
    {
        putw(number, data);
    }
    fclose(data);

    data = fopen("DATA", "rb");
    odd = fopen("ODD", "wb");
    even = fopen("EVEN", "wb");
    if (data == NULL || odd == NULL || even == NULL)
    {
        printf("Cannot open the files\n");
        getch();
        return 1;
    }

    /* Ask feof, because -1 can also be a number in the file */
    number = getw(data);
    while (!feof(data))
    {
        if (number % 2 == 0)
            putw(number, even);
        else
            putw(number, odd);
        number = getw(data);
    }
    fclose(data);
    fclose(odd);
    fclose(even);

    showFile("DATA");
    showFile("ODD");
    showFile("EVEN");

    getch();
    return 0;
}

void showFile(const char *name)
{
    FILE *file = fopen(name, "rb");
    int number;

    if (file == NULL)
        return;
    printf("%-5s:", name);
    number = getw(file);
    while (!feof(file))
    {
        printf(" %d", number);
        number = getw(file);
    }
    printf("\n");
    fclose(file);
}

/*
Output

Enter numbers, 0 ends the list: 12 7 9 24 31 50 0
DATA : 12 7 9 24 31 50
ODD  : 7 9 31
EVEN : 12 24 50
*/
