/*******************************************************
 Statement - Turn the marks of a student into a grade
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    int marks;
    char grade;
    clrscr();

    printf("Enter the marks (0 to 100): ");
    scanf("%d", &marks);

    if (marks < 0 || marks > 100)
    {
        printf("Please enter 0 to 100.\n");
        getch();
        return 0;
    }

    /* The first true condition decides. C skips the others. */
    if (marks >= 90)
    {
        grade = 'A';
    }
    else if (marks >= 80)
    {
        grade = 'B';
    }
    else if (marks >= 70)
    {
        grade = 'C';
    }
    else if (marks >= 60)
    {
        grade = 'D';
    }
    else if (marks >= 40)
    {
        grade = 'E';
    }
    else
    {
        grade = 'F';
    }

    printf("Grade: %c\n", grade);

    getch();
    return 0;
}

/*
Output

Run 1
Enter the marks (0 to 100): 84
Grade: B

Run 2
Enter the marks (0 to 100): 35
Grade: F
*/
