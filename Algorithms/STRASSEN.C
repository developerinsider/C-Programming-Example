/*******************************************************
 Statement - Strassen: multiply two matrices with
             seven multiplications, not eight
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int a[2][2], b[2][2], c[2][2], m[8], i, j;
    clrscr();

    printf("First matrix, 2 x 2:\n");
    for (i = 0; i < 2; i++)
        for (j = 0; j < 2; j++)
            scanf("%d", &a[i][j]);
    printf("Second matrix, 2 x 2:\n");
    for (i = 0; i < 2; i++)
        for (j = 0; j < 2; j++)
            scanf("%d", &b[i][j]);

    m[1] = (a[0][0] + a[1][1]) * (b[0][0] + b[1][1]);
    m[2] = (a[1][0] + a[1][1]) * b[0][0];
    m[3] = a[0][0] * (b[0][1] - b[1][1]);
    m[4] = a[1][1] * (b[1][0] - b[0][0]);
    m[5] = (a[0][0] + a[0][1]) * b[1][1];
    m[6] = (a[1][0] - a[0][0]) * (b[0][0] + b[0][1]);
    m[7] = (a[0][1] - a[1][1]) * (b[1][0] + b[1][1]);

    /* From here on, only plus and minus */
    c[0][0] = m[1] + m[4] - m[5] + m[7];
    c[0][1] = m[3] + m[5];
    c[1][0] = m[2] + m[4];
    c[1][1] = m[1] - m[2] + m[3] + m[6];

    printf("\n");
    for (i = 1; i <= 7; i++)
        printf("m%d = %d\n", i, m[i]);
    printf("\nProduct:\n");
    for (i = 0; i < 2; i++)
        printf("%6d %6d\n", c[i][0], c[i][1]);

    getch();
    return 0;
}

/*
Output

First matrix, 2 x 2:
1 2
3 4
Second matrix, 2 x 2:
5 6
7 8

m1 = 65
m2 = 35
m3 = -2
m4 = 8
m5 = 24
m6 = 22
m7 = -30

Product:
    19     22
    43     50
*/
