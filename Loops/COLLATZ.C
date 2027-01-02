/*******************************************************
 Statement - Collatz: half of an even number, 3n + 1 of an odd one
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    unsigned long n, largest;
    int steps = 0;
    clrscr();

    printf("Number (1 to 10000): ");
    scanf("%lu", &n);
    if (n < 1 || n > 10000)
    {
        printf("Please enter 1 to 10000.\n");
        getch();
        return 0;
    }

    largest = n;
    printf("\n%7lu", n);
    while (n != 1)
    {
        if (n % 2 == 0)
            n = n / 2;
        else
            n = 3 * n + 1;
        if (n > largest)
            largest = n;
        steps++;
        if (steps % 10 == 0)
            printf("\n");
        printf("%7lu", n);
    }
    printf("\n\nSteps: %d\nLargest number: %lu\n", steps, largest);

    getch();
    return 0;
}

/*
Output

Number (1 to 10000): 27

     27     82     41    124     62     31     94     47    142     71
    214    107    322    161    484    242    121    364    182     91
    274    137    412    206    103    310    155    466    233    700
    350    175    526    263    790    395   1186    593   1780    890
    445   1336    668    334    167    502    251    754    377   1132
    566    283    850    425   1276    638    319    958    479   1438
    719   2158   1079   3238   1619   4858   2429   7288   3644   1822
    911   2734   1367   4102   2051   6154   3077   9232   4616   2308
   1154    577   1732    866    433   1300    650    325    976    488
    244    122     61    184     92     46     23     70     35    106
     53    160     80     40     20     10      5     16      8      4
      2      1

Steps: 111
Largest number: 9232
*/
