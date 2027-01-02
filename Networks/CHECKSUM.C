/*******************************************************
 Statement - Internet checksum with 16-bit words
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 20

/* Adds all words. What goes beyond 16 bits is added again. */
unsigned add(unsigned word[], int count)
{
    unsigned long sum = 0;
    int i;

    for (i = 0; i < count; i++)
    {
        sum = sum + word[i];
        sum = (sum & 0xFFFFUL) + (sum >> 16);
    }
    return (unsigned)sum;
}

int main(void)
{
    unsigned word[MAX + 1], sum;
    int count, i;
    clrscr();

    printf("How many words (1 to %d)? ", MAX);
    scanf("%d", &count);
    if (count < 1 || count > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }
    printf("Words in hex: ");
    for (i = 0; i < count; i++)
        scanf("%x", &word[i]);

    /* The checksum is the sum with all bits turned around */
    sum = add(word, count);
    word[count] = ~sum & 0xFFFF;
    printf("\nSum:      %04X\n", sum);
    printf("Checksum: %04X\n", word[count]);

    /* The receiver adds the checksum, too, and expects FFFF */
    sum = add(word, count + 1);
    printf("\nReceiver: %04X, %s\n", sum,
           sum == 0xFFFF ? "all right" : "there is an error");
    word[0] = word[0] ^ 1;
    sum = add(word, count + 1);
    printf("With one wrong bit: %04X, %s\n", sum,
           sum == 0xFFFF ? "all right" : "there is an error");

    getch();
    return 0;
}

/*
Output

How many words (1 to 20)? 9
Words in hex: 4500 0073 0000 4000 4011 C0A8 0001 C0A8 00C7

Sum:      479E
Checksum: B861

Receiver: FFFF, all right
With one wrong bit: 0001, there is an error
*/
