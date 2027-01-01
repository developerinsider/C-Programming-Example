/*******************************************************
 Statement - Print four number patterns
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
    printf("Rows (1 to 9)   : ");
    scanf("%d", &rows);
    if (pattern < 1 || pattern > 4 || rows < 1 || rows > 9)
    {
        printf("One of these numbers does not fit.\n");
        getch();
        return 0;
    }

    for (row = 1; row <= rows; row++)
    {
        switch (pattern)
        {
            case 1:                          /* 1, 12, 123 */
                for (i = 1; i <= row; i++)
                    printf("%d", i);
                break;
            case 2:                          /* 1, 22, 333 */
                for (i = 1; i <= row; i++)
                    printf("%d", row);
                break;
            case 3:                          /* 123, 12, 1 */
                for (i = 1; i <= rows - row + 1; i++)
                    printf("%d", i);
                break;
            case 4:                          /* 1, 121, 12321 */
                for (i = 1; i <= rows - row; i++)
                    printf(" ");
                for (i = 1; i <= row; i++)
                    printf("%d", i);
                for (i = row - 1; i >= 1; i--)
                    printf("%d", i);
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
Rows (1 to 9)   : 4
1
12
123
1234

Run 2
Pattern (1 to 4): 2
Rows (1 to 9)   : 4
1
22
333
4444

Run 3
Pattern (1 to 4): 3
Rows (1 to 9)   : 4
1234
123
12
1

Run 4
Pattern (1 to 4): 4
Rows (1 to 9)   : 4
   1
  121
 12321
1234321
*/
