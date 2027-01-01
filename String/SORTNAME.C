/*******************************************************
 Statement - Sort names in alphabetical order
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <string.h>
#include <conio.h>

#define MAX 10
#define SIZE 31

int main(void)
{
    char name[MAX][SIZE], x[SIZE];
    int count, i, j;
    clrscr();

    printf("How many names (1 to %d)? ", MAX);
    scanf("%d", &count);
    if (count < 1 || count > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }
    for (i = 0; i < count; i++)
    {
        printf("Name %d: ", i + 1);
        scanf(" %30[^\n]", name[i]);
    }

    /* Bubble sort: swap two neighbors in the wrong order */
    for (i = count - 1; i > 0; i--)
    {
        for (j = 0; j < i; j++)
        {
            if (strcmp(name[j], name[j + 1]) > 0)
            {
                strcpy(x, name[j]);
                strcpy(name[j], name[j + 1]);
                strcpy(name[j + 1], x);
            }
        }
    }

    printf("\nSorted:\n");
    for (i = 0; i < count; i++)
        printf("%s\n", name[i]);

    getch();
    return 0;
}

/*
Output

How many names (1 to 10)? 5
Name 1: Ravi
Name 2: Asha
Name 3: Meera
Name 4: Anu
Name 5: Kiran Rao

Sorted:
Anu
Asha
Kiran Rao
Meera
Ravi
*/
