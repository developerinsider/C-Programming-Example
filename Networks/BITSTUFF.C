/*******************************************************
 Statement - Bit stuffing: a 0 after five ones
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <string.h>
#include <conio.h>

#define FLAG "01111110"

int main(void)
{
    char data[41], sent[60], back[60];
    int i, n = 0, ones = 0;
    clrscr();

    printf("Data bits: ");
    scanf("%40s", data);
    if (strspn(data, "01") != strlen(data))
    {
        printf("Please enter 0 and 1 only.\n");
        getch();
        return 0;
    }

    /* The sender: no six ones in a row, because that is a flag */
    for (i = 0; data[i] != '\0'; i++)
    {
        sent[n++] = data[i];
        ones = data[i] == '1' ? ones + 1 : 0;
        if (ones == 5)
        {
            sent[n++] = '0';
            ones = 0;
        }
    }
    sent[n] = '\0';
    printf("\nStuffed:  %s\n", sent);
    printf("Frame:    %s %s %s\n", FLAG, sent, FLAG);

    /* The receiver: throw away the 0 after five ones */
    n = ones = 0;
    for (i = 0; sent[i] != '\0'; i++)
    {
        back[n++] = sent[i];
        ones = sent[i] == '1' ? ones + 1 : 0;
        if (ones == 5)
        {
            i++;
            ones = 0;
        }
    }
    back[n] = '\0';
    printf("Received: %s\n", back);

    getch();
    return 0;
}

/*
Output

Data bits: 0111111011111011

Stuffed:  011111010111110011
Frame:    01111110 011111010111110011 01111110
Received: 0111111011111011
*/
