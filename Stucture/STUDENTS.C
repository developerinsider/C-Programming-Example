/*******************************************************
 Statement - Store students in an array of structures and
             find out who is above the average
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 10

struct student
{
    int roll;
    char name[20];
    double marks;
};

int main(void)
{
    struct student list[MAX];
    int count, i;
    double marks, sum = 0, average;
    clrscr();

    printf("How many students (1 to %d)? ", MAX);
    scanf("%d", &count);
    if (count < 1 || count > MAX)
    {
        printf("Please enter 1 to %d.\n", MAX);
        getch();
        return 0;
    }

    printf("Roll number, name and marks:\n");
    for (i = 0; i < count; i++)
    {
        /* Turbo C cannot read a double straight into an array
           of structures, so it goes through a variable */
        scanf("%d %19s %lf", &list[i].roll, list[i].name,
              &marks);
        list[i].marks = marks;
        sum = sum + marks;
    }
    average = sum / count;

    printf("\n%-5s%-20s%7s\n", "Roll", "Name", "Marks");
    for (i = 0; i < count; i++)
    {
        printf("%-5d%-20s%7.2f  %s\n", list[i].roll,
               list[i].name, list[i].marks,
               list[i].marks > average ? "above" :
               list[i].marks < average ? "below" : "average");
    }
    printf("Average of the class: %.2f\n", average);

    getch();
    return 0;
}

/*
Output

How many students (1 to 10)? 3
Roll number, name and marks:
1 Asha 91.5
2 Ravi 64
3 Meera 78.5

Roll Name                  Marks
1    Asha                  91.50  above
2    Ravi                  64.00  below
3    Meera                 78.50  above
Average of the class: 78.00
*/
