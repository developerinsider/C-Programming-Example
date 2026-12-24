/*******************************************************
 Statement - Check whether a text is a subsequence
             of another text
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <string.h>
#include <conio.h>

int isSubsequence(char small[], char large[]);

int main(void)
{
    char small[100], large[100];
    clrscr();

    printf("Enter the long text : ");
    fgets(large, sizeof(large), stdin);
    large[strcspn(large, "\n")] = '\0';

    printf("Enter the short text: ");
    fgets(small, sizeof(small), stdin);
    small[strcspn(small, "\n")] = '\0';

    if (isSubsequence(small, large))
        printf("Yes, it is a subsequence.\n");
    else
        printf("No, it is not a subsequence.\n");

    getch();
    return 0;
}

int isSubsequence(char small[], char large[])
{
    int found = 0;
    int i;

    /* Walk through the long text once. Each time we meet the
       letter we wait for, we wait for the next one. */
    for (i = 0; large[i] != '\0'; i++)
    {
        if (small[found] == '\0')
            break;
        if (small[found] == large[i])
            found++;
    }

    /* All letters found means that we are at the end */
    return small[found] == '\0';
}

/*
Output

Run 1
Enter the long text : developer
Enter the short text: dvlpr
Yes, it is a subsequence.

Run 2
Enter the long text : cat
Enter the short text: act
No, it is not a subsequence.
*/
