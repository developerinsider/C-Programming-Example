/*******************************************************
 Statement - Longest common subsequence of two words
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <string.h>
#include <conio.h>

#define MAX 20

int main(void)
{
    char a[MAX + 1], b[MAX + 1], common[MAX + 1];
    int length[MAX + 1][MAX + 1];
    int i, j, n, m, k;
    clrscr();

    printf("First word:  ");
    scanf("%20s", a);
    printf("Second word: ");
    scanf("%20s", b);
    n = (int)strlen(a);
    m = (int)strlen(b);

    /* length[i][j]: the result for the first i and j letters */
    for (i = 0; i <= n; i++)
    {
        for (j = 0; j <= m; j++)
        {
            if (i == 0 || j == 0)
                length[i][j] = 0;
            else if (a[i - 1] == b[j - 1])
                length[i][j] = length[i - 1][j - 1] + 1;
            else if (length[i - 1][j] >= length[i][j - 1])
                length[i][j] = length[i - 1][j];
            else
                length[i][j] = length[i][j - 1];
        }
    }

    printf("\n     ");
    for (j = 0; j < m; j++)
        printf("%3c", b[j]);
    printf("\n");
    for (i = 0; i <= n; i++)
    {
        printf("%c ", i == 0 ? ' ' : a[i - 1]);
        for (j = 0; j <= m; j++)
            printf("%3d", length[i][j]);
        printf("\n");
    }

    /* Go back from the corner and collect the common letters */
    k = length[n][m];
    common[k] = '\0';
    i = n;
    j = m;
    while (k > 0)
    {
        if (a[i - 1] == b[j - 1])
        {
            common[--k] = a[i - 1];
            i--;
            j--;
        }
        else if (length[i - 1][j] >= length[i][j - 1])
            i--;
        else
            j--;
    }
    printf("\nCommon: %s (%d letters)\n", common, length[n][m]);

    getch();
    return 0;
}

/*
Output

First word:  AGGTAB
Second word: GXTXAYB

       G  X  T  X  A  Y  B
    0  0  0  0  0  0  0  0
A   0  0  0  0  0  1  1  1
G   0  1  1  1  1  1  1  1
G   0  1  1  1  1  1  1  1
T   0  1  1  2  2  2  2  2
A   0  1  1  2  2  3  3  3
B   0  1  1  2  2  3  3  4

Common: GTAB (4 letters)
*/
