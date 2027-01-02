/*******************************************************
 Statement - CRC: find errors in data with a division
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <string.h>
#include <conio.h>

/* Divides the bits by the generator. Only the remainder is
   left in the last places. */
void divide(char bits[], char generator[])
{
    int i, k, length = (int)strlen(generator);

    for (i = 0; i + length <= (int)strlen(bits); i++)
    {
        if (bits[i] == '0')
            continue;
        for (k = 0; k < length; k++)    /* XOR, bit by bit */
            bits[i + k] = (char)(bits[i + k] == generator[k]
                                 ? '0' : '1');
    }
}

int main(void)
{
    char data[41], generator[18], work[60], sent[60];
    int i, check, wrong;
    clrscr();

    printf("Data bits: ");
    scanf("%40s", data);
    printf("Generator: ");
    scanf("%17s", generator);
    check = (int)strlen(generator) - 1;
    if (check < 1 || generator[0] != '1' ||
        strspn(data, "01") != strlen(data) ||
        strspn(generator, "01") != strlen(generator))
    {
        printf("Only 0 and 1, and the generator starts with 1.\n");
        getch();
        return 0;
    }

    /* The sender adds zeros and calculates the remainder */
    strcpy(work, data);
    for (i = 0; i < check; i++)
        strcat(work, "0");
    divide(work, generator);
    strcpy(sent, data);
    strcat(sent, work + strlen(data));
    printf("\nCRC: %s\nSent: %s\n", work + strlen(data), sent);

    printf("\nWhich bit should be wrong (0 = none)? ");
    scanf("%d", &wrong);
    wrong--;
    if (wrong >= 0 && wrong < (int)strlen(sent))
        sent[wrong] = (char)(sent[wrong] == '0' ? '1' : '0');
    printf("Received: %s\n", sent);

    /* The receiver divides everything: no remainder, no error */
    divide(sent, generator);
    printf("Remainder: %s, %s\n", sent + strlen(data),
           strchr(sent, '1') ? "there is an error" : "all right");

    getch();
    return 0;
}

/*
Output

Data bits: 1101011011
Generator: 10011

CRC: 1110
Sent: 11010110111110

Which bit should be wrong (0 = none)? 5
Received: 11011110111110
Remainder: 1010, there is an error
*/
