/*******************************************************
 Statement - Hamming code (7,4): find and repair a wrong bit
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int bit[8], i, number, wrong, place;
    char data[5];
    clrscr();

    printf("Four data bits: ");
    scanf("%4s", data);
    for (i = 0; i < 4; i++)
    {
        if (data[i] != '0' && data[i] != '1')
        {
            printf("Please enter 0 and 1 only.\n");
            getch();
            return 0;
        }
    }

    /* The places 1, 2 and 4 are for the check bits */
    bit[3] = data[0] - '0';
    bit[5] = data[1] - '0';
    bit[6] = data[2] - '0';
    bit[7] = data[3] - '0';
    bit[1] = bit[3] ^ bit[5] ^ bit[7];
    bit[2] = bit[3] ^ bit[6] ^ bit[7];
    bit[4] = bit[5] ^ bit[6] ^ bit[7];

    printf("Code: ");
    for (i = 1; i <= 7; i++)
        printf("%d", bit[i]);

    printf("\n\nWhich bit should be wrong (0 = none)? ");
    scanf("%d", &wrong);
    if (wrong >= 1 && wrong <= 7)
        bit[wrong] = !bit[wrong];
    printf("Received:  ");
    for (i = 1; i <= 7; i++)
        printf("%d", bit[i]);

    /* Each check looks at the places that contain its number */
    printf("\n\n");
    place = 0;
    for (number = 1; number <= 4; number = number * 2)
    {
        int sum = 0;
        for (i = 1; i <= 7; i++)
            if (i & number)
                sum = sum ^ bit[i];
        printf("Check %d: %s\n", number, sum ? "wrong" : "right");
        if (sum)
            place = place + number;
    }

    if (place == 0)
        printf("No error.\n");
    else
    {
        bit[place] = !bit[place];
        printf("Bit %d was wrong. Repaired: ", place);
        for (i = 1; i <= 7; i++)
            printf("%d", bit[i]);
        printf("\n");
    }

    getch();
    return 0;
}

/*
Output

Four data bits: 1011
Code: 0110011

Which bit should be wrong (0 = none)? 5
Received:  0110111

Check 1: wrong
Check 2: right
Check 4: wrong
Bit 5 was wrong. Repaired: 0110011
*/
