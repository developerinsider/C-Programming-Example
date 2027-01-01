/*******************************************************
 Statement - Print four patterns of letters
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int pattern, rows, row, i;
    clrscr();

    printf("Pattern (1 to 4): ");
    scanf("%d", &pattern);
    printf("Rows (1 to 20)  : ");
    scanf("%d", &rows);
    if (pattern < 1 || pattern > 4 || rows < 1 || rows > 20)
    {
        printf("One of these numbers does not fit.\n");
        getch();
        return 0;
    }

    /* 'A' + 0 is A, 'A' + 1 is B, and so on */
    for (row = 0; row < rows; row++)
    {
        switch (pattern)
        {
            case 1:                          /* A, AB, ABC */
                for (i = 0; i <= row; i++)
                    printf("%c", 'A' + i);
                break;
            case 2:                          /* AAA, BB, C */
                for (i = 0; i < rows - row; i++)
                    printf("%c", 'A' + row);
                break;
            case 3:                          /* ABC, AB, A */
                for (i = 0; i < rows - row; i++)
                    printf("%c", 'A' + i);
                break;
            case 4:                          /* A, ABA, ABCBA */
                for (i = 1; i < rows - row; i++)
                    printf(" ");
                for (i = 0; i <= row; i++)
                    printf("%c", 'A' + i);
                for (i = row - 1; i >= 0; i--)
                    printf("%c", 'A' + i);
                break;
        }
        printf("\n");
    }

    getch();
    return 0;
}

/*
Output

Run 1
Pattern (1 to 4): 1
Rows (1 to 20)  : 4
A
AB
ABC
ABCD

Run 2
Pattern (1 to 4): 2
Rows (1 to 20)  : 4
AAAA
BBB
CC
D

Run 3
Pattern (1 to 4): 3
Rows (1 to 20)  : 4
ABCD
ABC
AB
A

Run 4
Pattern (1 to 4): 4
Rows (1 to 20)  : 4
   A
  ABA
 ABCBA
ABCDCBA
*/
