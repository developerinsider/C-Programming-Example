/*******************************************************
 Statement - Roman numerals: both directions
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <conio.h>

#define KINDS 13

int value[KINDS] = {1000, 900, 500, 400, 100, 90, 50, 40, 10, 9,
                    5, 4, 1};
const char *sign[KINDS] = {"M", "CM", "D", "CD", "C", "XC", "L",
                           "XL", "X", "IX", "V", "IV", "I"};

void toRoman(int number, char roman[])
{
    int i;

    roman[0] = '\0';
    for (i = 0; i < KINDS; i++)
        while (number >= value[i])    /* the largest one first */
        {
            strcat(roman, sign[i]);
            number = number - value[i];
        }
}

/* Takes the signs in the same order. 0 means a mistake. */
int toNumber(char roman[])
{
    int i, number = 0, length;
    char *p = roman, check[20];

    for (i = 0; i < KINDS; i++)
    {
        length = (int)strlen(sign[i]);
        while (strncmp(p, sign[i], length) == 0)
        {
            number = number + value[i];
            p = p + length;
        }
    }
    if (*p != '\0' || number > 3999)
        return 0;
    /* IIII and VX are wrong, so turn the result back */
    toRoman(number, check);
    return strcmp(check, roman) == 0 ? number : 0;
}

int main(void)
{
    char text[20], roman[20];
    int number = 0, i;
    clrscr();

    printf("A number (1 to 3999) or a Roman numeral: ");
    scanf("%15s", text);

    if (isdigit(text[0]))
    {
        for (i = 0; isdigit(text[i]) && i < 4; i++)
            number = number * 10 + text[i] - '0';
        if (text[i] != '\0' || number < 1 || number > 3999)
            printf("Please enter 1 to 3999.\n");
        else
        {
            toRoman(number, roman);
            printf("%d = %s\n", number, roman);
        }
    }
    else
    {
        for (i = 0; text[i] != '\0'; i++)
            text[i] = (char)toupper(text[i]);
        number = toNumber(text);
        if (number > 0)
            printf("%s = %d\n", text, number);
        else
            printf("%s is not a Roman numeral.\n", text);
    }

    getch();
    return 0;
}

/*
Output

Run 1
A number (1 to 3999) or a Roman numeral: 1994
1994 = MCMXCIV

Run 2
A number (1 to 3999) or a Roman numeral: mmxxvii
MMXXVII = 2027
*/
