/*******************************************************
 Statement - Leaky bucket: send data at a steady rate
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 15

int main(void)
{
    int packet[MAX], count, size, rate, second = 0;
    int bucket = 0, sent, lost, allLost = 0, i, arrives;
    clrscr();

    printf("Size of the bucket: ");
    scanf("%d", &size);
    printf("Leaves per second: ");
    scanf("%d", &rate);
    printf("How many seconds with new data (1 to %d)? ", MAX);
    scanf("%d", &count);
    if (size < 1 || rate < 1 || count < 1 || count > MAX)
    {
        printf("This does not work.\n");
        getch();
        return 0;
    }
    printf("Data in each second: ");
    for (i = 0; i < count; i++)
        scanf("%d", &packet[i]);

    printf("\nSecond  Arrives  Lost  Sent  In the bucket\n");
    while (second < count || bucket > 0)
    {
        arrives = second < count ? packet[second] : 0;
        bucket = bucket + arrives;
        lost = 0;
        if (bucket > size)    /* the bucket overflows */
        {
            lost = bucket - size;
            bucket = size;
        }
        sent = bucket < rate ? bucket : rate;
        bucket = bucket - sent;
        allLost = allLost + lost;
        second++;
        printf("%6d %8d %5d %5d %14d\n", second, arrives, lost,
               sent, bucket);
    }
    printf("\nLost together: %d\n", allLost);

    getch();
    return 0;
}

/*
Output

Size of the bucket: 8
Leaves per second: 3
How many seconds with new data (1 to 15)? 5
Data in each second: 4 8 0 6 2

Second  Arrives  Lost  Sent  In the bucket
     1        4     0     3              1
     2        8     1     3              5
     3        0     0     3              2
     4        6     0     3              5
     5        2     0     3              4
     6        0     0     3              1
     7        0     0     1              0

Lost together: 1
*/
